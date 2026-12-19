/* Rolento (fighter 47): the animations, PL2F_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl2f_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl2f_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl2f.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl2f_GROUP_tbl     a group's animations
   pl2f_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl2f_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl2f_shot_NN, pl2f_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl2f_unused_NN     frames that nothing reaches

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

extern const Sint32 pl2f_nml_00[], pl2f_nml_01[], pl2f_nml_02[], pl2f_nml_03[], pl2f_nml_04[], pl2f_nml_05[],
	pl2f_nml_06[], pl2f_nml_06_loop[], pl2f_nml_07[], pl2f_nml_08[], pl2f_nml_09[], pl2f_nml_09_loop[],
	pl2f_nml_10[], pl2f_nml_11[], pl2f_nml_12[], pl2f_nml_12_loop[], pl2f_nml_13[], pl2f_nml_14[],
	pl2f_nml_15[], pl2f_nml_15_loop[], pl2f_nml_16[], pl2f_nml_16_loop[], pl2f_nml_17[], pl2f_nml_17_loop[],
	pl2f_nml_18[], pl2f_nml_51[], pl2f_nml_19[], pl2f_nml_19_loop[], pl2f_nml_20[], pl2f_nml_20_loop[],
	pl2f_nml_37[], pl2f_nml_38[], pl2f_nml_21[], pl2f_nml_22[], pl2f_nml_23[], pl2f_nml_23_loop[],
	pl2f_nml_52[], pl2f_nml_24[], pl2f_nml_25[], pl2f_nml_26[], pl2f_nml_26_loop[], pl2f_dm_44[], pl2f_dm_35[],
	pl2f_nml_27[], pl2f_nml_28[], pl2f_nml_29[], pl2f_nml_29_loop[], pl2f_dm_45[], pl2f_nml_64[],
	pl2f_nml_65[], pl2f_nml_66[], pl2f_nml_69[], pl2f_nml_69_loop[], pl2f_nml_70[], pl2f_nml_67[],
	pl2f_nml_68[], pl2f_nml_61[], pl2f_nml_62[], pl2f_nml_62_loop[], pl2f_dm_30[], pl2f_dm_31[], pl2f_nml_30[],
	pl2f_nml_31[], pl2f_nml_33[], pl2f_nml_35[], pl2f_nml_36[], pl2f_nml_36_loop[], pl2f_nml_80[],
	pl2f_nml_39[], pl2f_nml_39_loop[], pl2f_nml_40[], pl2f_nml_44[], pl2f_nml_44_loop[], pl2f_nml_45[],
	pl2f_nml_46[], pl2f_nml_46_loop[], pl2f_nml_47[], pl2f_nml_47_loop[], pl2f_nml_48[], pl2f_nml_48_loop[],
	pl2f_nml_42[], pl2f_nml_42_loop[], pl2f_unused_00[], pl2f_dm_00[], pl2f_dm_01[], pl2f_dm_01_loop[],
	pl2f_dm_02[], pl2f_dm_02_loop[], pl2f_dm_03[], pl2f_dm_03_loop[], pl2f_dm_04[], pl2f_dm_04_loop[],
	pl2f_dm_05[], pl2f_dm_05_loop[], pl2f_dm_06[], pl2f_dm_06_loop[], pl2f_dm_07[], pl2f_dm_07_loop[],
	pl2f_dm_08[], pl2f_dm_08_loop[], pl2f_dm_09[], pl2f_dm_09_loop[], pl2f_dm_34[], pl2f_dm_19[],
	pl2f_dm_19_loop[], pl2f_dm_20[], pl2f_dm_21[], pl2f_dm_22[], pl2f_dm_27[], pl2f_dm_32[], pl2f_dm_32_loop[],
	pl2f_dm_33[], pl2f_dm_33_loop[], pl2f_dm_23[], pl2f_unused_01[], pl2f_dm_46[], pl2f_dm_36[], pl2f_dm_37[],
	pl2f_dm_39[], pl2f_dm_41[], pl2f_dm_42[], pl2f_dm_24[], pl2f_dm_24_loop[], pl2f_dm_26[], pl2f_dm_25[],
	pl2f_dm_25_loop[], pl2f_dm_47[], pl2f_dm_48[], pl2f_unused_02[], pl2f_atck_00[], pl2f_atck_02[],
	pl2f_atck_04[], pl2f_nml_71[], pl2f_atck_05[], pl2f_atck_06[], pl2f_atck_08[], pl2f_atck_09[],
	pl2f_atck_10[], pl2f_nml_72[], pl2f_atck_12[], pl2f_atck_13[], pl2f_atck_14[], pl2f_atck_15[],
	pl2f_atck_16[], pl2f_atck_17[], pl2f_atck_18[], pl2f_atck_18_loop[], pl2f_atck_19[], pl2f_atck_19_loop[],
	pl2f_atck_20[], pl2f_atck_20_loop[], pl2f_atck_21[], pl2f_atck_21_loop[], pl2f_atck_22[],
	pl2f_atck_22_loop[], pl2f_atck_23[], pl2f_atck_23_loop[], pl2f_atck_24[], pl2f_atck_24_loop[],
	pl2f_atck_25[], pl2f_atck_25_loop[], pl2f_atck_26[], pl2f_atck_26_loop[], pl2f_atck_27[],
	pl2f_atck_27_loop[], pl2f_atck_28[], pl2f_atck_28_loop[], pl2f_atck_29[], pl2f_atck_29_loop[],
	pl2f_atck_30[], pl2f_atck_30_loop[], pl2f_own_57[], pl2f_own_57_loop[], pl2f_nml_32[], pl2f_nml_34[],
	pl2f_nml_54[], pl2f_nml_56[], pl2f_own_60[], pl2f_own_61[], pl2f_own_00[], pl2f_own_01[], pl2f_nml_58[],
	pl2f_own_06[], pl2f_own_07[], pl2f_own_02[], pl2f_own_05[], pl2f_own_03[], pl2f_own_04[], pl2f_own_08[],
	pl2f_own_09[], pl2f_own_10[], pl2f_own_10_loop[], pl2f_own_11[], pl2f_own_11_loop[], pl2f_own_12[],
	pl2f_own_15[], pl2f_own_13[], pl2f_own_16[], pl2f_own_14[], pl2f_own_17[], pl2f_own_18[], pl2f_own_25[],
	pl2f_own_26[], pl2f_own_27[], pl2f_own_28[], pl2f_own_29[], pl2f_own_30[], pl2f_own_31[], pl2f_own_32[],
	pl2f_own_33[], pl2f_own_34[], pl2f_own_35[], pl2f_own_36[], pl2f_own_37[], pl2f_own_37_loop[],
	pl2f_own_38[], pl2f_own_39[], pl2f_own_40[], pl2f_own_41[], pl2f_own_42[], pl2f_own_43[], pl2f_own_47[],
	pl2f_own_48[], pl2f_own_49[], pl2f_own_62[], pl2f_own_63[], pl2f_own_50[], pl2f_own_53[], pl2f_own_54[],
	pl2f_own_55[], pl2f_own_56[], pl2f_own_51[], pl2f_own_52[], pl2f_own_19[], pl2f_own_19_loop[],
	pl2f_own_20[], pl2f_own_20_loop[], pl2f_own_21[], pl2f_own_21_loop[], pl2f_own_22[], pl2f_own_24[],
	pl2f_own_46[], pl2f_own_44[], pl2f_own_45[], pl2f_own_65[], pl2f_ef_80[], pl2f_ef_79[], pl2f_shot_00[],
	pl2f_shot_01[], pl2f_shot_02[], pl2f_shot_29[], pl2f_shot_06[], pl2f_shot_07[], pl2f_shot_08[],
	pl2f_shot_09[], pl2f_shot_10[], pl2f_shot_11[], pl2f_shot_17[], pl2f_shot_18[], pl2f_shot_19[],
	pl2f_shot_26[], pl2f_shot_27[], pl2f_shot_28[], pl2f_shot_20[], pl2f_shot_21[], pl2f_shot_22[],
	pl2f_shot_23[], pl2f_shot_24[], pl2f_shot_25[], pl2f_shot_03[], pl2f_shot_04[], pl2f_shot_05[],
	pl2f_shot_12[], pl2f_shot_13[], pl2f_shot_14[], pl2f_shot_15[], pl2f_shot_16[], pl2f_ef_00[], pl2f_ef_02[],
	pl2f_ef_03[], pl2f_ef_04[], pl2f_ef_05[], pl2f_ef_06[], pl2f_ef_07[], pl2f_ef_08[], pl2f_ef_09[],
	pl2f_ef_10[], pl2f_ef_11[], pl2f_ef_12[], pl2f_ef_13[], pl2f_ef_14[], pl2f_ef_15[], pl2f_ef_96[],
	pl2f_ef_97[], pl2f_ef_98[], pl2f_ef_99[], pl2f_ef_100[], pl2f_ef_101[], pl2f_ef_102[], pl2f_ef_103[],
	pl2f_ef_104[], pl2f_ef_105[], pl2f_ef_106[], pl2f_ef_83[], pl2f_ef_84[], pl2f_ef_85[], pl2f_ef_82[],
	pl2f_ef_81[], pl2f_ef_86[], pl2f_ef_87[], pl2f_ef_88[], pl2f_ef_90[], pl2f_ef_89[], pl2f_ef_91[],
	pl2f_ef_92[], pl2f_ef_92_loop[], pl2f_ef_93[], pl2f_ef_94[], pl2f_ef_95[], pl2f_ef_16[], pl2f_ef_17[],
	pl2f_ef_18[], pl2f_ef_19[], pl2f_ef_20[], pl2f_ef_21[], pl2f_ef_22[], pl2f_ef_23[], pl2f_ef_24[],
	pl2f_ef_25[], pl2f_ef_26[], pl2f_ef_27[], pl2f_ef_28[], pl2f_ef_29[], pl2f_ef_30[], pl2f_ef_31[],
	pl2f_ef_32[], pl2f_ef_33[], pl2f_ef_34[], pl2f_ef_35[], pl2f_ef_36[], pl2f_ef_37[], pl2f_ef_38[],
	pl2f_ef_39[], pl2f_ef_40[], pl2f_ef_41[], pl2f_ef_42[], pl2f_ef_43[], pl2f_ef_44[], pl2f_ef_45[],
	pl2f_ef_46[], pl2f_ef_47[], pl2f_ef_48[], pl2f_ef_49[], pl2f_ef_50[], pl2f_ef_51[], pl2f_ef_52[],
	pl2f_ef_53[], pl2f_ef_54[], pl2f_ef_55[], pl2f_ef_56[], pl2f_ef_57[], pl2f_ef_58[], pl2f_ef_59[],
	pl2f_ef_60[], pl2f_ef_61[], pl2f_ef_62[], pl2f_ef_63[], pl2f_ef_64[], pl2f_ef_65[], pl2f_ef_66[],
	pl2f_ef_67[], pl2f_ef_68[], pl2f_ef_69[], pl2f_ef_70[], pl2f_ef_71[], pl2f_ef_72[], pl2f_ef_73[],
	pl2f_ef_74[], pl2f_ef_78[], pl2f_ef_75[];
extern const Sint32 *const pl2f_unk_04[], *const pl2f_nml_tbl[], *const pl2f_own_tbl[], *const pl2f_atck_tbl[],
	*const pl2f_dm_tbl[], *const pl2f_shot_tbl[], *const pl2f_ef_tbl[];
extern const Sint32 *const *const pl2f_grp_tbl[];
extern const void *const pl2f_char_head[];

const void *const pl2f_char_head[] = {
	pl2f_grp_tbl, pl2f_unk_04, pl2f_shot_tbl, pl2f_ef_tbl,
};

const Sint32 *const pl2f_unk_04[] = {
	pl2f_own_00, pl2f_own_01, pl2f_own_51, pl2f_own_52, 0,
};

const Sint32 *const *const pl2f_grp_tbl[] = {
	pl2f_nml_tbl, pl2f_dm_tbl, pl2f_own_tbl, pl2f_atck_tbl, pl2f_nml_tbl, pl2f_dm_tbl,
	pl2f_own_tbl, pl2f_atck_tbl, pl2f_nml_tbl, pl2f_dm_tbl, pl2f_own_tbl, pl2f_atck_tbl,
};

const Sint32 *const pl2f_nml_tbl[] = {
	pl2f_nml_00, pl2f_nml_01, pl2f_nml_02, pl2f_nml_03, pl2f_nml_04, pl2f_nml_05,
	pl2f_nml_06, pl2f_nml_07, pl2f_nml_08, pl2f_nml_09, pl2f_nml_10, pl2f_nml_11,
	pl2f_nml_12, pl2f_nml_13, pl2f_nml_14, pl2f_nml_15, pl2f_nml_16, pl2f_nml_17,
	pl2f_nml_18, pl2f_nml_19, pl2f_nml_20, pl2f_nml_21, pl2f_nml_22, pl2f_nml_23,
	pl2f_nml_24, pl2f_nml_25, pl2f_nml_26, pl2f_nml_27, pl2f_nml_28, pl2f_nml_29,
	pl2f_nml_30, pl2f_nml_31, pl2f_nml_32, pl2f_nml_33, pl2f_nml_34, pl2f_nml_35,
	pl2f_nml_36, pl2f_nml_37, pl2f_nml_38, pl2f_nml_39, pl2f_nml_40, pl2f_nml_02,
	pl2f_nml_42, pl2f_nml_42, pl2f_nml_44, pl2f_nml_45, pl2f_nml_46, pl2f_nml_47,
	pl2f_nml_48, pl2f_nml_44, pl2f_nml_00, pl2f_nml_51, pl2f_nml_52, pl2f_nml_52,
	pl2f_nml_54, pl2f_nml_54, pl2f_nml_56, pl2f_nml_56, pl2f_nml_58, pl2f_nml_00,
	pl2f_nml_00, pl2f_nml_61, pl2f_nml_62, pl2f_nml_00, pl2f_nml_64, pl2f_nml_65,
	pl2f_nml_66, pl2f_nml_67, pl2f_nml_68, pl2f_nml_69, pl2f_nml_70, pl2f_nml_71,
	pl2f_nml_72, pl2f_nml_00, pl2f_nml_00, pl2f_nml_00, pl2f_nml_00, pl2f_nml_00,
	pl2f_nml_00, pl2f_nml_00, pl2f_nml_80, 0,
};

const Sint32 *const pl2f_own_tbl[] = {
	pl2f_own_00, pl2f_own_01, pl2f_own_02, pl2f_own_03, pl2f_own_04, pl2f_own_05,
	pl2f_own_06, pl2f_own_07, pl2f_own_08, pl2f_own_09, pl2f_own_10, pl2f_own_11,
	pl2f_own_12, pl2f_own_13, pl2f_own_14, pl2f_own_15, pl2f_own_16, pl2f_own_17,
	pl2f_own_18, pl2f_own_19, pl2f_own_20, pl2f_own_21, pl2f_own_22, pl2f_own_22,
	pl2f_own_24, pl2f_own_25, pl2f_own_26, pl2f_own_27, pl2f_own_28, pl2f_own_29,
	pl2f_own_30, pl2f_own_31, pl2f_own_32, pl2f_own_33, pl2f_own_34, pl2f_own_35,
	pl2f_own_36, pl2f_own_37, pl2f_own_38, pl2f_own_39, pl2f_own_40, pl2f_own_41,
	pl2f_own_42, pl2f_own_43, pl2f_own_44, pl2f_own_45, pl2f_own_46, pl2f_own_47,
	pl2f_own_48, pl2f_own_49, pl2f_own_50, pl2f_own_51, pl2f_own_52, pl2f_own_53,
	pl2f_own_54, pl2f_own_55, pl2f_own_56, pl2f_own_57, pl2f_nml_54, pl2f_nml_56,
	pl2f_own_60, pl2f_own_61, pl2f_own_62, pl2f_own_63, pl2f_nml_58, pl2f_own_65,
	pl2f_own_24, 0,
};

const Sint32 *const pl2f_atck_tbl[] = {
	pl2f_atck_00, pl2f_atck_00, pl2f_atck_02, pl2f_atck_02, pl2f_atck_04, pl2f_atck_05,
	pl2f_atck_06, pl2f_atck_06, pl2f_atck_08, pl2f_atck_09, pl2f_atck_10, pl2f_atck_10,
	pl2f_atck_12, pl2f_atck_13, pl2f_atck_14, pl2f_atck_15, pl2f_atck_16, pl2f_atck_17,
	pl2f_atck_18, pl2f_atck_19, pl2f_atck_20, pl2f_atck_21, pl2f_atck_22, pl2f_atck_23,
	pl2f_atck_24, pl2f_atck_25, pl2f_atck_26, pl2f_atck_27, pl2f_atck_28, pl2f_atck_29,
	pl2f_atck_30, 0,
};

const Sint32 *const pl2f_dm_tbl[] = {
	pl2f_dm_00, pl2f_dm_01, pl2f_dm_02, pl2f_dm_03, pl2f_dm_04, pl2f_dm_05,
	pl2f_dm_06, pl2f_dm_07, pl2f_dm_08, pl2f_dm_09, pl2f_nml_21, pl2f_nml_22,
	pl2f_nml_23, pl2f_nml_24, pl2f_nml_25, pl2f_nml_26, pl2f_nml_27, pl2f_nml_28,
	pl2f_nml_29, pl2f_dm_19, pl2f_dm_20, pl2f_dm_21, pl2f_dm_22, pl2f_dm_23,
	pl2f_dm_24, pl2f_dm_25, pl2f_dm_26, pl2f_dm_27, pl2f_dm_19, pl2f_dm_21,
	pl2f_dm_30, pl2f_dm_31, pl2f_dm_32, pl2f_dm_33, pl2f_dm_34, pl2f_dm_35,
	pl2f_dm_36, pl2f_dm_37, pl2f_dm_37, pl2f_dm_39, pl2f_dm_39, pl2f_dm_41,
	pl2f_dm_42, pl2f_nml_52, pl2f_dm_44, pl2f_dm_45, pl2f_dm_46, pl2f_dm_47,
	pl2f_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl2f_win0, pl2f_appear3, vs2a_appear6, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 59: pl_nage_on; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl2f_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    35,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    37,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl2f_nml_01[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl2f_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl2f_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl2f_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    48,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl2f_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl2f_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    71,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl2f_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    74,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    75,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl2f_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_16_loop ),
};

/* nml 17: pl2f_appear2, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl2f_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl2f_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl2f_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl2f_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    85,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    87,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl2f_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    90,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    76,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    76,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl2f_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   149,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   152,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl2f_nml_38[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2f_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl2f_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2f_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_23_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl2f_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    0,   5,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    93,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2f_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl2f_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: rolent_catch_ck, grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2f_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_26_loop ),
};

const Sint32 pl2f_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   2,    0,   5,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl2f_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 27: pl_guard_set */
const Sint32 pl2f_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl2f_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_29_loop ),
};

/* dm 45: pl_dm20 */
const Sint32 pl2f_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   102,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   540,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   541,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   162,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   163,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   162,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl2f_nml_69[] = {
	CG_FRAME(     4,          0,    0,    0,   312, 0x3029,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_69_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_69_loop ),
};

/* nml 70: pl_mv112 */
const Sint32 pl2f_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl2f_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   114,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   114,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   114,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl2f_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   236,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   236,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   236,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl2f_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   165,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   166,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl2f_nml_62[] = {
	CG_FRAME(     4,          0,  -32,    1,   534,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   537,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    47,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_62_loop ),
};

const Sint32 pl2f_dm_30[] = {
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   492,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_30 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl2f_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   492,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   489,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_31 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl2f_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   131,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   132,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    1,   133,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    1,   133,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   36,    0,   134,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    49,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    48,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   492,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   489,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_31 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl2f_nml_33[] = {
	CG_FRAME(     4,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,  -32,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl2f_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 36: pl2f_appear0 */
const Sint32 pl2f_nml_36[] = {
	CG_FRAME(     4,          0,    0,    1,   106, 0x3038,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    52,          0,    0,    0,   106,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,  16,    0,  16,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_36_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   490,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_36_loop ),
};

/* nml 80: vs2a_appear0 */
const Sint32 pl2f_nml_80[] = {
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    90,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    89,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    76,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_NEXT( pl2f_own_16 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl2f_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   313, 0x3029,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl2f_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   312, 0x3035,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 44: pl2f_win2 (44 + no) */
const Sint32 pl2f_nml_44[] = {
	CG_FRAME(     4,          0,    0,    2,    47,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   386,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x3031,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,  16,    0,  33,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,  29,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    3,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_44_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_44_loop ),
};

const Sint32 pl2f_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   113,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   117,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    0,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    2,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    3,   120,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    4,   121, 0xf003,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   122,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   123,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   124,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_46[] = {
	CG_FRAME(     4,          0,    0,    2,    47,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   386,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x3031,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    4,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    5,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_46_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_46_loop ),
};

const Sint32 pl2f_nml_47[] = {
	CG_FRAME(     4,          0,    0,    2,    47,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   386,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x3031,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    6,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_47_loop ),
};

const Sint32 pl2f_nml_48[] = {
	CG_FRAME(     4,          0,    0,    2,    47,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   386,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x3031,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    7,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    8,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    9,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   10,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   11,    1,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   130,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_48_loop ),
};

/* nml 42: pl2f_lose2, plxx_lost2, pl_here_ck; nml 43: pl2f_lose2, plxx_lost2 */
const Sint32 pl2f_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   113,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    23,          0,    0,    1,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_nml_42_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    3,   119,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_42_loop ),
};

const Sint32 pl2f_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_unused_00 ),
};

const Sint32 pl2f_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   444,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   445,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   446,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   447,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   444,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   452,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   453,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   454,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   455,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   542,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   543,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   544,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   545,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   501,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   503,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   505,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   506,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   507,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   463,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   464,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   465,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   466,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   467,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   468,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   460,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   461,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   461,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   464,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   464,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   464,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_00 ),
};

const Sint32 pl2f_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2f_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_01_loop ),
};

const Sint32 pl2f_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2f_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl2f_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   447,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2f_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_03_loop ),
};

const Sint32 pl2f_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2f_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2f_dm_04_loop ),
};

const Sint32 pl2f_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2f_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2f_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl2f_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   454,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2f_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2f_dm_06_loop ),
};

const Sint32 pl2f_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   456,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2f_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   456,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2f_dm_07_loop ),
};

const Sint32 pl2f_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2f_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   456,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2f_dm_08_loop ),
};

const Sint32 pl2f_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   459,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   458,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2f_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   456,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2f_dm_09_loop ),
};

const Sint32 pl2f_dm_34[] = {
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
};

/* dm 19: pl2f_win312, pl2f_lose32 */
const Sint32 pl2f_dm_19[] = {
	CG_FRAME(     9,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl2f_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl2f_dm_19_loop ),
};

/* dm 20: pl2f_win313, pl2f_lose33, pl_dm41 */
const Sint32 pl2f_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2f_dm_20 ),
};

/* dm 21: pl2f_win314, pl2f_lose34, pl_dm42 */
const Sint32 pl2f_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   465,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl2f_win315, pl2f_lose35, pl_dm43 */
const Sint32 pl2f_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   467,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl2f_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   468,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2f_dm_27 ),
};

const Sint32 pl2f_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   455,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
};

const Sint32 pl2f_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_NEXT( pl2f_dm_32_loop ),
};

const Sint32 pl2f_dm_33[] = {
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl2f_dm_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   463,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl2f_dm_33_loop ),
};

const Sint32 pl2f_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   515,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   516,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_unused_01 ),
};

const Sint32 pl2f_dm_46[] = {
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   518,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   467,     -1,  90,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl2f_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   519,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl2f_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   521,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl2f_dm_39[] = {
	CG_FRAME(    10,          0,    0,    0,   523,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl2f_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   524,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl2f_dm_42[] = {
	CG_FRAME(     8,  FRAME_END,    0,    0,   525,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
};

const Sint32 pl2f_dm_24[] = {
	CG_FRAME(     2,          0,    0,    0,   519,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    76,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl2f_dm_26[] = {
	CG_FRAME(    12,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl2f_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl2f_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   546,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   548,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   569, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   570,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 48: pl_dm01 */
const Sint32 pl2f_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   546,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   548,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   550, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   551,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   553,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   558,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   562,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    0,   519,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   520,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   521,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   522,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   523,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   524,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   526,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   527,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   528,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   529,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   530,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   531,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_unused_02 ),
};

const Sint32 pl2f_atck_00[] = {
	CG_FRAME(     1,          0,    0,    0,   168, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168, 0x3025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   169,     -1,  46,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   168,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172, 0x1221,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   174, 0x3026,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   173,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   174,     -1,  89,   71,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_04[] = {
	CG_FRAME(     4,          1,    0,    0,   176,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177, 0x1322,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   177, 0x3027,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,  67,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,  68,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   182,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl2f_nml_71[] = {
	CG_FRAME(     4,          1,    0,    0,   176,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177, 0x1322,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   177, 0x3027,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,  67,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,  68,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   182,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_05[] = {
	CG_FRAME(     6,          0,    0,    0,   434,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   435, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   435, 0x3027,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  93,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437, 0x302a,  94,    0,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  94,   74,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  94,    0,   3,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     8,          0,    0,    0,   439,     -1,  94,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   440,     -1,  94,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_06[] = {
	CG_FRAME(     3,          4,    0,    0,   183,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184, 0x1123,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   185,     -1,  69,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   186,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_08[] = {
	CG_FRAME(     3,          3,    0,    0,   190,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   192,     -1,  51,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   193,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   183,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184, 0x1224,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   443,     -1,  72,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   443,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   186,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199, 0x1325,  95,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200,     -1,  95,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl2f_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199, 0x1325,  95,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200,     -1,  95,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   202, 0x1120,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   202, 0x3025,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   203,     -1,  31,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   202,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   201,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   211,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212, 0x1221,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   213, 0x3029,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   206,     -1,  37,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   207,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   208,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   209,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210,     -1,  37,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   211,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   213,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   214,     -1,  37,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   201,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   215,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   217, 0x1322,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   217, 0x3027,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,  52,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   221,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   201,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   224, 0x1123,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   225,     -1,  34,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   225,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   224,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   223,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   -1,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   227, 0x1224,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  35,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   228,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   227,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   226,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   230, 0x1325,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   231,     -1,  29,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   232,     -1,  29,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   232,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   224,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   233, 0x1120,  80,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   233, 0x3025,  80,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   234,     -1,  39,   20,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_18_loop ),
};

const Sint32 pl2f_atck_19[] = {
	CG_FRAME(     5,          0,    0,    0,   242,     -1,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243, 0x1221,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   244,     -1,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   246,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   248,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   253,     -1,  41,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_19_loop ),
};

const Sint32 pl2f_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238, 0x1322,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238, 0x3027,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,  40,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   240,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_20_loop ),
};

const Sint32 pl2f_atck_21[] = {
	CG_FRAME(     3,          0,    0,    0,   254,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1123,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   256,     -1,  42,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_21_loop ),
};

const Sint32 pl2f_atck_22[] = {
	CG_FRAME(     6,          0,    0,    0,   257,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1224,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   260,     -1,  43,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_22_loop ),
};

const Sint32 pl2f_atck_23[] = {
	CG_FRAME(     6,          0,    0,    0,   257,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1325,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   260,     -1,  96,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_23_loop ),
};

const Sint32 pl2f_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   233, 0x1120,  80,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   233, 0x3025,  80,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   234,     -1,  39,   20,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_24_loop ),
};

const Sint32 pl2f_atck_25[] = {
	CG_FRAME(     5,          0,    0,    0,   242,     -1,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243, 0x1221,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,  41,   21,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   244,     -1,  41,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   246,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   248,     -1,  41,   22,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252,     -1,  41,   23,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   253,     -1,  41,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_25_loop ),
};

const Sint32 pl2f_atck_26[] = {
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  80,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238, 0x1322,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238, 0x3027,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,  40,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   240,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,  80,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_26_loop ),
};

const Sint32 pl2f_atck_27[] = {
	CG_FRAME(     3,          0,    0,    0,   254,     -1,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1123,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   256,     -1,  42,   25,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_27_loop ),
};

const Sint32 pl2f_atck_28[] = {
	CG_FRAME(     6,          0,    0,    0,   257,     -1,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1224,  43,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   260,     -1,  43,   26,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_28_loop ),
};

const Sint32 pl2f_atck_29[] = {
	CG_FRAME(     6,          0,    0,    0,   257,     -1,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  80,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1325,  96,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   260,     -1,  96,   27,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_29_loop ),
};

const Sint32 pl2f_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356, 0x1224,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358, 0x302b,  21,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   358,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   359,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    48, 0x1440,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_atck_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_atck_30_loop ),
};

/* own 57: pl2f_jatck_set, pl2f_sp80, pl2f_jlv_k1_set */
const Sint32 pl2f_own_57[] = {
	CG_FRAME(     3,          0,    0,    0,   349, 0x1021,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350, 0x3006,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   352,     -1,  45,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_57_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   352,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_57_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl2f_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   109,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   110,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   12,    0,   111,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl2f_nml_34[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_nml_00 ),
};

/* nml 54: pl_move20; nml 55: pl_move20 */
const Sint32 pl2f_nml_54[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl2f_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   140,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   142,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_60[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,   143,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_61[] = {
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   147,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: pl2f_nage00 */
const Sint32 pl2f_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   262,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   263,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264, 0x300c,  16,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265, 0x3027,  16,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   268,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   269,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   270,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   271,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   272,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   272,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 1: pl2f_nage10 */
const Sint32 pl2f_own_01[] = {
	CG_FRAME(     1,          0,    0,    1,   262,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   262,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    48,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    -1,          0,    0,    4,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   274,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   275,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on */
const Sint32 pl2f_nml_58[] = {
	CG_FRAME(     1,          0,    0,    1,   148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   101,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    -1,          0,    0,    4,   273,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   274,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   275,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl2f_spc1 */
const Sint32 pl2f_own_06[] = {
	CG_FRAME(    -1,          0,    0,    0,   349,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 7: pl2f_spc1 */
const Sint32 pl2f_own_07[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   350,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl2f_sp81, pl2f_spc1 */
const Sint32 pl2f_own_02[] = {
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   352,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 5: pl2f_spc3 */
const Sint32 pl2f_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_04[] = {
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 8: pl2f_spb0 */
const Sint32 pl2f_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,   361, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   365, 0x3009,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_09[] = {
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_10_loop ),
};

const Sint32 pl2f_own_11[] = {
	CG_FRAME(     8,          0,    0,    0,    90,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_11_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    84,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_11_loop ),
};

/* own 12: pl2f_sp40 (12 + atck_level) */
const Sint32 pl2f_own_12[] = {
	CG_FRAME(     1,          0,    0,    0,   282,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   283,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    1,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
};

/* own 15: pl2f_sp42 (15 + atck_level) */
const Sint32 pl2f_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,    90,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     3,          0,    0,    0,    89,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    88,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280, 0x3018,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     3,          0,    0,    1,   279, 0x302c,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_13[] = {
	CG_FRAME(     1,          0,    0,    0,   282,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   283,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    1,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
};

const Sint32 pl2f_own_16[] = {
	CG_FRAME(     3,          0,    0,    0,    90,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     3,          0,    0,    0,    89,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    88,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280, 0x3018,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     3,          0,    0,    1,   279, 0x302c,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_14[] = {
	CG_FRAME(     1,          0,    0,    0,   282,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   283,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    1,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
};

const Sint32 pl2f_own_17[] = {
	CG_FRAME(     3,          0,    0,    0,    90,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     3,          0,    0,    0,    89,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    88,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280, 0x3018,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     3,          0,    0,    1,   279, 0x302c,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1,  80,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: vs2a_appear5, pl2f_sp45_land */
const Sint32 pl2f_own_18[] = {
	CG_FRAME(     5,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 25: pl2f_sp70 (25 + atck_level) */
const Sint32 pl2f_own_25[] = {
	CG_FRAME(     6,          0,    0,    1,   374,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_26[] = {
	CG_FRAME(     6,          0,    0,    1,   374,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_27[] = {
	CG_FRAME(     6,          0,    0,    1,   374,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 28: pl2f_sp7_atck_set (28 + dir) */
const Sint32 pl2f_own_28[] = {
	CG_FRAME(     7,          0,    0,    1,   288,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   290, 0x302b,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291, 0x143c,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x300b,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237, 0x1022,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238, 0x3027,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239,     -1,  81,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  81,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_29[] = {
	CG_FRAME(     7,          0,    0,    1,   288,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   290, 0x302b,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291, 0x143c,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x300b,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237, 0x1022,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238, 0x3027,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239,     -1,  81,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  81,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_30[] = {
	CG_FRAME(     7,          0,    0,    1,   288,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   290, 0x302b,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291, 0x143c,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x300b,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237, 0x1022,  44,    0,   8,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238, 0x3027,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239,     -1,  81,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  81,   70,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl2f_sp73 */
const Sint32 pl2f_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 32: pl2f_sp50, pl2f_sp53_e3 */
const Sint32 pl2f_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    90,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    89,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    88,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    87,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    86,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    85,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    84,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl2f_sp52 */
const Sint32 pl2f_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 34: pl2f_sp53_e1 (34 + dir) */
const Sint32 pl2f_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  82,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  82,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,  82,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   492,     -1,  82,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_34 ),
};

const Sint32 pl2f_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  82,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  82,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,  82,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   492,     -1,  82,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_35 ),
};

const Sint32 pl2f_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  82,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  82,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,  82,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   492,     -1,  82,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_36 ),
};

/* own 37: pl2f_sp55 */
const Sint32 pl2f_own_37[] = {
	CG_FRAME(     5,          0,    0,    0,    80,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    81,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_37_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_37_loop ),
};

/* own 38: pl2f_sp54_miss, pl2f_sp56 */
const Sint32 pl2f_own_38[] = {
	CG_FRAME(     6,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 39: pl2f_sp60 */
const Sint32 pl2f_own_39[] = {
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    48,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    48,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 40: pl2f_sp61 */
const Sint32 pl2f_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    86,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    85,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    84,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl2f_sp62 */
const Sint32 pl2f_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   286,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   287,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 42: pl2f_sp63 */
const Sint32 pl2f_own_42[] = {
	CG_FRAME(     3,          0,    0,    0,   291,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   294,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    80,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    81,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 43: pl2f_sp6_land */
const Sint32 pl2f_own_43[] = {
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 47: pl2f_sp10 */
const Sint32 pl2f_own_47[] = {
	CG_FRAME(     3,          0,    0,    2,    92,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    91, 0x300f,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   372,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    2,   373,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   374,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   374,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 48: pl2f_sp11 */
const Sint32 pl2f_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   489,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_48 ),
};

/* own 49: pl2f_sp12 */
const Sint32 pl2f_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    97,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   376,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    49,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    47,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 62: pl2f_sp20 */
const Sint32 pl2f_own_62[] = {
	CG_FRAME(     4,          0,    0,    2,   411,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    1,   411, 0x3038,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   412,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   413,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   414,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   415,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   96,     0 ),
	CG_FRAME(     3,          0,    0,    2,   416,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     3,          0,    0,    2,   417,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   98,     0 ),
	CG_FRAME(     3,          0,    0,    2,   418,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   99,     0 ),
	CG_FRAME(     3,          0,    0,    2,   419,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  100,     0 ),
	CG_FRAME(     3,          0,    0,    2,   420,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  101,     0 ),
	CG_FRAME(     3,          0,    0,    2,   421,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  102,     0 ),
	CG_FRAME(     2,          0,    0,    2,   422,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  103,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    2,   422,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  103,     0 ),
};

/* own 63: pl2f_sp21 */
const Sint32 pl2f_own_63[] = {
	CG_FRAME(     3,          0,    0,    0,   400,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  104,     0 ),
	CG_FRAME(    10,          0,    0,    0,   401, 0x301c,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  105,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x3027,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,  106,     0 ),
	CG_FRAME(     3,          0,    0,    1,   179,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    19,          0,    0,    0,   181,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   442,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 50: pl2f_sp00 */
const Sint32 pl2f_own_50[] = {
	CG_FRAME(     2,          0,    0,    2,    47,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   377,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   378, 0x301b,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   378,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
};

/* own 53: pl2f_sp01 (53 + atck_level) */
const Sint32 pl2f_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    2,   381,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    3,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    4,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    5,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    6,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    7,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    8,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    9,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,   10,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,   11,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,   12,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,   13,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,   14,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     2,          0,    0,   15,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   16,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
};

const Sint32 pl2f_own_54[] = {
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,    0,    1,   380,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    2,   381,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     1,          0,    0,    3,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    4,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    5,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     1,          0,    0,    6,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     1,          0,    0,    7,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     1,          0,    0,    8,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     1,          0,    0,    9,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     1,          0,    0,   10,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,   11,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     1,          0,    0,   12,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     1,          0,    0,   13,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,   14,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,          0,    0,   15,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     1,          0,    0,   16,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,   17,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,   18,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     1,          0,    0,   19,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     1,          0,    0,   20,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     1,          0,    0,   21,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     1,          0,    0,   22,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     1,          0,    0,   23,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     1,          0,    0,   24,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     1,          0,    0,   25,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     1,          0,    0,   26,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     1,          0,    0,   27,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     1,          0,    0,   28,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     1,          0,    0,   29,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     1,          0,    0,   30,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   31,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
};

const Sint32 pl2f_own_55[] = {
	CG_FRAME(     2,          0,    0, -128,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,    0,    2,   381,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     1,          0,    0,    4,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    6,   382,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     1,          0,    0,    8,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     1,          0,    0,   10,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,   12,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     1,          0,    0,   14,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,          0,    0,   16,   383,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,   18,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     1,          0,    0,   20,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     1,          0,    0,   22,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     1,          0,    0,   24,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     1,          0,    0,   26,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     1,          0,    0,   28,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     1,          0,    0,   30,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     1,          0,    0,   32,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     1,          0,    0,   34,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     1,          0,    0,   36,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     1,          0,    0,   38,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   55,     0 ),
	CG_FRAME(     1,          0,    0,   40,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   57,     0 ),
	CG_FRAME(     1,          0,    0,   42,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   59,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   44,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   60,     0 ),
};

/* own 56: pl2f_sp02_miss */
const Sint32 pl2f_own_56[] = {
	CG_FRAME(     9,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 51: pl2f_sp001 */
const Sint32 pl2f_own_51[] = {
	CG_FRAME(     4,          0,    0,    1,   387,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,   69,     0 ),
	CG_FRAME(     8,          0,    0,    0,   388, 0x143c,  16,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   389,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(    -1,          0,    0,    0,   390,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391, 0x1440,  16,    0,  18,     0,   0,     0,   0,        0,     3,      0,   64,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     3,      0,   68,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     3,      0,   67,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   393,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     3,      0,   67,     0 ),
};

/* own 52: pl2f_sp006 */
const Sint32 pl2f_own_52[] = {
	CG_FRAME(    32,          0,    0,    1,   393,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     4,      0,   67,     0 ),
	CG_FRAME(     2,          0,    0,    1,   394, 0x3030,  16,    0,   3,     0,   0,     0,   0,        0,     4,      0,   65,     0 ),
	CG_FRAME(     2,          0,    0,    1,   395,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     4,      0,   66,     0 ),
	CG_FRAME(     2,          0,    0,    1,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     4,      0,   68,     0 ),
	CG_FRAME(     2,          0,    0,    1,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     4,      0,   67,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     5,      0,   68,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     5,      0,   67,     0 ),
	CG_FRAME(     8,          0,    0,    0,   391,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   397,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     9,  FRAME_END,    0,    0,   397,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
};

/* own 19: pl2f_sp30 */
const Sint32 pl2f_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   295,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   296, 0x143e,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   297, 0x3008,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   298,     -1,  74,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   298,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   298,     -1,  74,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   298,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299,     -1,  74,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299,     -1,  74,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    2,    0,   299,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_19_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   300,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   301,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   302,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   303,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   304,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   305,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   306,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   307,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_19_loop ),
};

/* own 20: pl2f_sp31 */
const Sint32 pl2f_own_20[] = {
	CG_FRAME(     4,          0,    0,   -1,   312,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   313,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   314,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   315,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   316,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   317,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   318,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   319,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   320,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321, 0x143e,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   322, 0x3009,  77,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   322,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   323,     -1,  74,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   323,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   324,     -1,  74,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   324,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    2,    0,   325,     -1,  74,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_20_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   325,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   326,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   327,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   328,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   329,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   330,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   324,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   324,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_20_loop ),
};

/* own 21: pl2f_sp32 */
const Sint32 pl2f_own_21[] = {
	CG_FRAME(     1,          0,    0,   48,   331,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   334,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   335,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   336,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   337,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   338,     -1,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   339, 0x143e,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   48,   340, 0x3019,  78,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   343,     -1,  78,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   344,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   345,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   346,     -1,  78,   61,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    3,    0,   347,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_21_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   340,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   343,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   344,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   345,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   346,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   347,     -1,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_own_21_loop ),
};

/* own 22: pl2f_sp3_exit (22 + no) */
const Sint32 pl2f_own_22[] = {
	CG_FRAME(     8,          0,    0,    0,   308,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_24[] = {
	CG_FRAME(    12,          0,    0,   32,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,   16,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 46: pl2f_sp90 */
const Sint32 pl2f_own_46[] = {
#ifdef CVS2_REV2
	CG_FRAME(    16,          0,    0,    0,   113,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   117,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    16,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

/* own 44: pl2f_spa0 */
const Sint32 pl2f_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   230, 0x1325,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   231,     -1,  29,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   232,     -1,  29,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   232,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   224,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_own_45[] = {
	CG_FRAME(    14,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   273,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 65: pl2f_sp02 */
const Sint32 pl2f_own_65[] = {
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    2,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     1,          0,    0,    3,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    4,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    5,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     1,          0,    0,    6,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     1,          0,    0,    7,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     1,          0,    0,    8,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     1,          0,    0,    9,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     1,          0,    0,   10,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,   11,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     1,          0,    0,   12,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     1,          0,    0,   13,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,   14,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,          0,    0,   15,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     1,          0,    0,   16,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,   17,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,   18,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     1,          0,    0,   19,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     1,          0,    0,   20,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     1,          0,    0,   21,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     1,          0,    0,   22,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     1,          0,    0,   23,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     1,          0,    0,   24,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     1,          0,    0,   25,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     1,          0,    0,   26,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     1,          0,    0,   27,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     1,          0,    0,   28,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     1,          0,    0,   29,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     1,          0,    0,   30,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     1,          0,    0,   31,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     1,          0,    0,   32,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     1,          0,    0,   33,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     1,          0,    0,   34,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     1,          0,    0,   35,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     1,          0,    0,   36,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     1,          0,    0,   37,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   54,     0 ),
	CG_FRAME(     1,          0,    0,   38,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   55,     0 ),
	CG_FRAME(     1,          0,    0,   39,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     1,          0,    0,   40,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   57,     0 ),
	CG_FRAME(     1,          0,    0,   41,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   58,     0 ),
	CG_FRAME(     1,          0,    0,   42,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   59,     0 ),
	CG_FRAME(     1,          0,    0,   43,   386,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     1,      1,   60,     1 ),
	CG_FRAME(     1,          0,    0,   44,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   60,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,   45,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   60,     0 ),
	CG_NEXT( pl2f_own_65 ),
};

const Sint32 *const pl2f_shot_tbl[] = {
	pl2f_shot_00, pl2f_shot_01, pl2f_shot_02, pl2f_shot_03, pl2f_shot_04, pl2f_shot_05,
	pl2f_shot_06, pl2f_shot_07, pl2f_shot_08, pl2f_shot_09, pl2f_shot_10, pl2f_shot_11,
	pl2f_shot_12, pl2f_shot_13, pl2f_shot_14, pl2f_shot_15, pl2f_shot_16, pl2f_shot_17,
	pl2f_shot_18, pl2f_shot_19, pl2f_shot_20, pl2f_shot_21, pl2f_shot_22, pl2f_shot_23,
	pl2f_shot_24, pl2f_shot_25, pl2f_shot_26, pl2f_shot_27, pl2f_shot_28, pl2f_shot_29,
	0,
};

const Sint32 *const pl2f_ef_tbl[] = {
	pl2f_ef_00, pl2f_ef_00, pl2f_ef_02, pl2f_ef_03, pl2f_ef_04, pl2f_ef_05,
	pl2f_ef_06, pl2f_ef_07, pl2f_ef_08, pl2f_ef_09, pl2f_ef_10, pl2f_ef_11,
	pl2f_ef_12, pl2f_ef_13, pl2f_ef_14, pl2f_ef_15, pl2f_ef_16, pl2f_ef_17,
	pl2f_ef_18, pl2f_ef_19, pl2f_ef_20, pl2f_ef_21, pl2f_ef_22, pl2f_ef_23,
	pl2f_ef_24, pl2f_ef_25, pl2f_ef_26, pl2f_ef_27, pl2f_ef_28, pl2f_ef_29,
	pl2f_ef_30, pl2f_ef_31, pl2f_ef_32, pl2f_ef_33, pl2f_ef_34, pl2f_ef_35,
	pl2f_ef_36, pl2f_ef_37, pl2f_ef_38, pl2f_ef_39, pl2f_ef_40, pl2f_ef_41,
	pl2f_ef_42, pl2f_ef_43, pl2f_ef_44, pl2f_ef_45, pl2f_ef_46, pl2f_ef_47,
	pl2f_ef_48, pl2f_ef_49, pl2f_ef_50, pl2f_ef_51, pl2f_ef_52, pl2f_ef_53,
	pl2f_ef_54, pl2f_ef_55, pl2f_ef_56, pl2f_ef_57, pl2f_ef_58, pl2f_ef_59,
	pl2f_ef_60, pl2f_ef_61, pl2f_ef_62, pl2f_ef_63, pl2f_ef_64, pl2f_ef_65,
	pl2f_ef_66, pl2f_ef_67, pl2f_ef_68, pl2f_ef_69, pl2f_ef_70, pl2f_ef_71,
	pl2f_ef_72, pl2f_ef_73, pl2f_ef_74, pl2f_ef_75, pl2f_ef_00, pl2f_ef_00,
	pl2f_ef_78, pl2f_ef_79, pl2f_ef_80, pl2f_ef_81, pl2f_ef_82, pl2f_ef_83,
	pl2f_ef_84, pl2f_ef_85, pl2f_ef_86, pl2f_ef_87, pl2f_ef_88, pl2f_ef_89,
	pl2f_ef_90, pl2f_ef_91, pl2f_ef_92, pl2f_ef_93, pl2f_ef_94, pl2f_ef_95,
	pl2f_ef_96, pl2f_ef_97, pl2f_ef_98, pl2f_ef_99, pl2f_ef_100, pl2f_ef_101,
	pl2f_ef_102, pl2f_ef_103, pl2f_ef_104, pl2f_ef_105, pl2f_ef_106, 0,
};

const Sint32 pl2f_ef_80[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   574,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   575,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   576,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   577,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   578,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2f_ef_79[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   599,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   600,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   601,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   602,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   603,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   604,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   605,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   606,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   607,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   608,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   609,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   610,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   611,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   612,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   613,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   614,     -1 ),
	CG_NEXT( pl2f_ef_79 ),
};

const Sint32 pl2f_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_01[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   581,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_02[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   580,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_29[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_06[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_07[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_08[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_09[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   592,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_10[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   593,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_11[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   594,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_17[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_18[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_19[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_26[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_27[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_28[] = {
	CG_FRAME(    24,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   583,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_20[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_22[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_23[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   592,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_24[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   593,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_25[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   594,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,   579,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   580,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   582,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   583,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   584,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   585,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   586,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   587,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   588,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   590,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   591,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   593,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   594,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_shot_03 ),
};

const Sint32 pl2f_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,   599,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   600,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   602,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   603,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   606,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   614,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2f_shot_04 ),
};

const Sint32 pl2f_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,   615,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   617,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   618,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   619,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   620,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   621,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   622,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   624,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_12[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   0,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_13[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   0,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_14[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   0,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_15[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_shot_16[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    -1,     -1,   0,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2f_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   799,     -1 ),
};

const Sint32 pl2f_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   800,     -1 ),
};

const Sint32 pl2f_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   801,     -1 ),
};

const Sint32 pl2f_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   802,     -1 ),
};

const Sint32 pl2f_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   803,     -1 ),
};

const Sint32 pl2f_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   804,     -1 ),
};

const Sint32 pl2f_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   805,     -1 ),
};

const Sint32 pl2f_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   806,     -1 ),
};

const Sint32 pl2f_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   807,     -1 ),
};

const Sint32 pl2f_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   808,     -1 ),
};

const Sint32 pl2f_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   809,     -1 ),
};

const Sint32 pl2f_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   810,     -1 ),
};

const Sint32 pl2f_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   811,     -1 ),
};

const Sint32 pl2f_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   812,     -1 ),
};

const Sint32 pl2f_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   813,     -1 ),
};

const Sint32 pl2f_ef_96[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   426,     -1 ),
};

const Sint32 pl2f_ef_97[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   427,     -1 ),
};

const Sint32 pl2f_ef_98[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   428,     -1 ),
};

const Sint32 pl2f_ef_99[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   429,     -1 ),
};

const Sint32 pl2f_ef_100[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   430,     -1 ),
};

const Sint32 pl2f_ef_101[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   431,     -1 ),
};

const Sint32 pl2f_ef_102[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   432,     -1 ),
};

const Sint32 pl2f_ef_103[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   433,     -1 ),
};

const Sint32 pl2f_ef_104[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   423,     -1 ),
};

const Sint32 pl2f_ef_105[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   424,     -1 ),
};

const Sint32 pl2f_ef_106[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   425,     -1 ),
};

const Sint32 pl2f_ef_83[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   599,     -1 ),
};

const Sint32 pl2f_ef_84[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   603,     -1 ),
};

const Sint32 pl2f_ef_85[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   608,     -1 ),
};

const Sint32 pl2f_ef_82[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   881,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   882,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   883,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   884,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   885,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   886,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   887,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   888,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   889,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   890,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   891,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   892,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2f_ef_81[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   893,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   894,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   895,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   896,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   897,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   898,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   899,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   900,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   901,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   902,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   903,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   904,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2f_ef_86[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   772,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   774,     -1 ),
	CG_EF_FRAME(    28,          0,    0,    0,   775,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   787,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   788,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   789,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   790,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   790,     -1 ),
};

const Sint32 pl2f_ef_87[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   776,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2f_ef_88[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   777,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   778,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   780,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   781,     -1 ),
};

const Sint32 pl2f_ef_90[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   792,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   793,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   781,     -1 ),
	CG_NEXT( pl2f_ef_90 ),
};

const Sint32 pl2f_ef_89[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   782,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   783,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   785,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   786,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   786,     -1 ),
};

const Sint32 pl2f_ef_91[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   796,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   797,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   798,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   786,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   798,     -1 ),
	CG_NEXT( pl2f_ef_91 ),
};

const Sint32 pl2f_ef_92[] = {
	CG_EF_FRAME(    28,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   777,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   778,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   780,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   792,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   793,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   781,     -1 ),
};

const Sint32 pl2f_ef_92_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   792,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   793,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   781,     -1 ),
	CG_NEXT( pl2f_ef_92_loop ),
};

const Sint32 pl2f_ef_93[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   772,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   774,     -1 ),
	CG_EF_FRAME(    28,          0,    0,    0,   775,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   776,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2f_ef_94[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   777,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   778,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   791,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   793,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   778,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   777,     -1 ),
	CG_EF_FRAME(    32, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl2f_ef_94 ),
};

const Sint32 pl2f_ef_95[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   782,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   783,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   786,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   795,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   797,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   798,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   786,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   783,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   782,     -1 ),
	CG_EF_FRAME(    32, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl2f_ef_95 ),
};

const Sint32 pl2f_ef_16[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   819,     -1 ),
};

const Sint32 pl2f_ef_17[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   820,     -1 ),
};

const Sint32 pl2f_ef_18[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   821,     -1 ),
};

const Sint32 pl2f_ef_19[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   822,     -1 ),
};

const Sint32 pl2f_ef_20[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   823,     -1 ),
};

const Sint32 pl2f_ef_21[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   824,     -1 ),
};

const Sint32 pl2f_ef_22[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   825,     -1 ),
};

const Sint32 pl2f_ef_23[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   826,     -1 ),
};

const Sint32 pl2f_ef_24[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   827,     -1 ),
};

const Sint32 pl2f_ef_25[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   828,     -1 ),
};

const Sint32 pl2f_ef_26[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   829,     -1 ),
};

const Sint32 pl2f_ef_27[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   830,     -1 ),
};

const Sint32 pl2f_ef_28[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   831,     -1 ),
};

const Sint32 pl2f_ef_29[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   832,     -1 ),
};

const Sint32 pl2f_ef_30[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   833,     -1 ),
};

const Sint32 pl2f_ef_31[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   834,     -1 ),
};

const Sint32 pl2f_ef_32[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   835,     -1 ),
};

const Sint32 pl2f_ef_33[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   836,     -1 ),
};

const Sint32 pl2f_ef_34[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   837,     -1 ),
};

const Sint32 pl2f_ef_35[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   838,     -1 ),
};

const Sint32 pl2f_ef_36[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   839,     -1 ),
};

const Sint32 pl2f_ef_37[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   840,     -1 ),
};

const Sint32 pl2f_ef_38[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   841,     -1 ),
};

const Sint32 pl2f_ef_39[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   842,     -1 ),
};

const Sint32 pl2f_ef_40[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   843,     -1 ),
};

const Sint32 pl2f_ef_41[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   844,     -1 ),
};

const Sint32 pl2f_ef_42[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   845,     -1 ),
};

const Sint32 pl2f_ef_43[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   846,     -1 ),
};

const Sint32 pl2f_ef_44[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   847,     -1 ),
};

const Sint32 pl2f_ef_45[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   848,     -1 ),
};

const Sint32 pl2f_ef_46[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   849,     -1 ),
};

const Sint32 pl2f_ef_47[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   850,     -1 ),
};

const Sint32 pl2f_ef_48[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   851,     -1 ),
};

const Sint32 pl2f_ef_49[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   852,     -1 ),
};

const Sint32 pl2f_ef_50[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   853,     -1 ),
};

const Sint32 pl2f_ef_51[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   854,     -1 ),
};

const Sint32 pl2f_ef_52[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   855,     -1 ),
};

const Sint32 pl2f_ef_53[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   856,     -1 ),
};

const Sint32 pl2f_ef_54[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   857,     -1 ),
};

const Sint32 pl2f_ef_55[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   858,     -1 ),
};

const Sint32 pl2f_ef_56[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   859,     -1 ),
};

const Sint32 pl2f_ef_57[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   860,     -1 ),
};

const Sint32 pl2f_ef_58[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   861,     -1 ),
};

const Sint32 pl2f_ef_59[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   862,     -1 ),
};

const Sint32 pl2f_ef_60[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   863,     -1 ),
};

const Sint32 pl2f_ef_61[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   864,     -1 ),
};

const Sint32 pl2f_ef_62[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   865,     -1 ),
};

const Sint32 pl2f_ef_63[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   866,     -1 ),
};

const Sint32 pl2f_ef_64[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   867,     -1 ),
};

const Sint32 pl2f_ef_65[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   868,     -1 ),
};

const Sint32 pl2f_ef_66[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   869,     -1 ),
};

const Sint32 pl2f_ef_67[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   870,     -1 ),
};

const Sint32 pl2f_ef_68[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   871,     -1 ),
};

const Sint32 pl2f_ef_69[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   872,     -1 ),
};

const Sint32 pl2f_ef_70[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   873,     -1 ),
};

const Sint32 pl2f_ef_71[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   874,     -1 ),
};

const Sint32 pl2f_ef_72[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   875,     -1 ),
};

const Sint32 pl2f_ef_73[] = {
	CG_EF_FRAME(    -1,          0,    0,    0,   876,     -1 ),
};

const Sint32 pl2f_ef_74[] = {
	CG_EF_FRAME(    -1, FRAME_LOOP,    0,    0,   877,     -1 ),
	CG_NEXT( pl2f_ef_16 ),
};

const Sint32 pl2f_ef_78[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   814,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   815,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   816,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   817,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   818,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   818,     -1 ),
};

const Sint32 pl2f_ef_75[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   878,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   879,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   880,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   880,     -1 ),
};

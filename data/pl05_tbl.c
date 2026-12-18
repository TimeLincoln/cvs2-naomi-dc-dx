/* Dhalsim (fighter 05): the animations, PL05_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl05_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl05_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl05.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl05_GROUP_tbl     a group's animations
   pl05_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl05_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl05_shot_NN, pl05_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl05_unused_NN     frames that nothing reaches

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

extern const Sint32 pl05_nml_00[], pl05_nml_01[], pl05_nml_02[], pl05_nml_03[], pl05_nml_04[], pl05_nml_05[],
	pl05_nml_06[], pl05_nml_06_loop[], pl05_nml_07[], pl05_nml_08[], pl05_nml_09[], pl05_nml_09_loop[],
	pl05_nml_10[], pl05_nml_11[], pl05_nml_12[], pl05_nml_12_loop[], pl05_nml_13[], pl05_nml_14[],
	pl05_nml_15[], pl05_nml_15_loop[], pl05_nml_16[], pl05_nml_16_loop[], pl05_nml_17[], pl05_nml_17_loop[],
	pl05_nml_18[], pl05_nml_51[], pl05_nml_19[], pl05_nml_19_loop[], pl05_nml_20[], pl05_nml_20_loop[],
	pl05_nml_32[], pl05_nml_34[], pl05_nml_37[], pl05_nml_37_loop[], pl05_nml_38[], pl05_nml_33[],
	pl05_nml_33_loop[], pl05_nml_35[], pl05_nml_21[], pl05_nml_22[], pl05_nml_23[], pl05_nml_23_loop[],
	pl05_nml_24[], pl05_nml_25[], pl05_nml_26[], pl05_nml_26_loop[], pl05_nml_27[], pl05_nml_28[],
	pl05_nml_29[], pl05_nml_29_loop[], pl05_nml_64[], pl05_nml_65[], pl05_nml_66[], pl05_nml_69[],
	pl05_nml_70[], pl05_nml_67[], pl05_nml_68[], pl05_nml_61[], pl05_nml_62[], pl05_nml_62_loop[],
	pl05_dm_30[], pl05_dm_31[], pl05_nml_30[], pl05_nml_31[], pl05_nml_36[], pl05_nml_36_loop[], pl05_nml_80[],
	pl05_nml_80_loop[], pl05_nml_44[], pl05_nml_44_loop[], pl05_nml_45[], pl05_nml_45_loop[], pl05_nml_46[],
	pl05_nml_46_loop[], pl05_nml_48[], pl05_nml_48_loop[], pl05_nml_47[], pl05_nml_42[], pl05_unused_00[],
	pl05_nml_39[], pl05_nml_39_loop[], pl05_nml_40[], pl05_dm_00[], pl05_dm_01[], pl05_dm_01_loop[],
	pl05_dm_02[], pl05_dm_02_loop[], pl05_dm_03[], pl05_dm_03_loop[], pl05_dm_04[], pl05_dm_04_loop[],
	pl05_dm_05[], pl05_dm_05_loop[], pl05_dm_06[], pl05_dm_06_loop[], pl05_dm_07[], pl05_dm_07_loop[],
	pl05_dm_08[], pl05_dm_08_loop[], pl05_dm_09[], pl05_dm_09_loop[], pl05_dm_34[], pl05_dm_19[],
	pl05_dm_19_loop[], pl05_dm_20[], pl05_dm_21[], pl05_dm_22[], pl05_dm_27[], pl05_dm_32[], pl05_dm_33[],
	pl05_dm_33_loop[], pl05_nml_52[], pl05_dm_44[], pl05_dm_35[], pl05_dm_45[], pl05_dm_23[],
	pl05_dm_23_loop[], pl05_dm_46[], pl05_dm_36[], pl05_dm_37[], pl05_dm_39[], pl05_dm_41[], pl05_dm_42[],
	pl05_dm_24[], pl05_dm_24_loop[], pl05_dm_26[], pl05_dm_25[], pl05_dm_25_loop[], pl05_dm_47[],
	pl05_dm_47_loop[], pl05_dm_48[], pl05_dm_48_loop[], pl05_atck_01[], pl05_atck_03[], pl05_atck_05[],
	pl05_atck_07[], pl05_atck_09[], pl05_atck_11[], pl05_atck_30[], pl05_atck_31[], pl05_atck_32[],
	pl05_atck_15[], pl05_atck_16[], pl05_atck_17[], pl05_atck_39[], pl05_atck_39_loop[], pl05_atck_40[],
	pl05_atck_40_loop[], pl05_atck_41[], pl05_atck_41_loop[], pl05_atck_42[], pl05_atck_42_loop[],
	pl05_atck_43[], pl05_atck_43_loop[], pl05_atck_44[], pl05_atck_44_loop[], pl05_atck_45[],
	pl05_atck_45_loop[], pl05_atck_46[], pl05_atck_46_loop[], pl05_atck_47[], pl05_atck_47_loop[],
	pl05_atck_48[], pl05_atck_48_loop[], pl05_atck_49[], pl05_atck_49_loop[], pl05_atck_50[],
	pl05_atck_50_loop[], pl05_atck_00[], pl05_atck_02[], pl05_atck_04[], pl05_atck_06[], pl05_atck_08[],
	pl05_atck_10[], pl05_atck_12[], pl05_atck_13[], pl05_atck_14[], pl05_atck_18[], pl05_atck_18_loop[],
	pl05_atck_19[], pl05_atck_19_loop[], pl05_atck_20[], pl05_atck_20_loop[], pl05_atck_21[],
	pl05_atck_21_loop[], pl05_atck_22[], pl05_atck_22_loop[], pl05_atck_23[], pl05_atck_23_loop[],
	pl05_atck_24[], pl05_atck_24_loop[], pl05_atck_25[], pl05_atck_25_loop[], pl05_atck_26[],
	pl05_atck_26_loop[], pl05_atck_27[], pl05_atck_27_loop[], pl05_atck_28[], pl05_atck_28_loop[],
	pl05_atck_29[], pl05_atck_29_loop[], pl05_atck_33[], pl05_atck_33_loop[], pl05_atck_36[],
	pl05_atck_36_loop[], pl05_atck_34[], pl05_atck_34_loop[], pl05_atck_37[], pl05_atck_37_loop[],
	pl05_atck_35[], pl05_atck_35_loop[], pl05_atck_38[], pl05_atck_38_loop[], pl05_own_45[],
	pl05_own_45_loop[], pl05_own_46[], pl05_own_46_loop[], pl05_own_24[], pl05_own_24_loop[], pl05_atck_51[],
	pl05_atck_51_loop[], pl05_atck_52[], pl05_atck_52_loop[], pl05_atck_53[], pl05_atck_53_loop[],
	pl05_atck_54[], pl05_atck_54_loop[], pl05_nml_71[], pl05_nml_72[], pl05_own_07[], pl05_own_07_loop[],
	pl05_own_08[], pl05_own_08_loop[], pl05_own_11[], pl05_own_11_loop[], pl05_own_12[], pl05_own_12_loop[],
	pl05_own_13[], pl05_own_13_loop[], pl05_own_14[], pl05_own_14_loop[], pl05_own_15[], pl05_own_15_loop[],
	pl05_own_16[], pl05_own_16_loop[], pl05_own_17[], pl05_own_17_loop[], pl05_own_18[], pl05_own_18_loop[],
	pl05_own_19[], pl05_own_19_loop[], pl05_own_20[], pl05_own_20_loop[], pl05_own_21[], pl05_own_21_loop[],
	pl05_own_42[], pl05_own_42_loop[], pl05_own_43[], pl05_own_43_loop[], pl05_nml_54[], pl05_nml_55[],
	pl05_nml_56[], pl05_own_03[], pl05_own_04[], pl05_own_04_loop[], pl05_own_05[], pl05_own_05_loop[],
	pl05_own_06[], pl05_own_06_loop[], pl05_own_02[], pl05_own_02_loop[], pl05_own_22[], pl05_own_22_loop[],
	pl05_own_23[], pl05_own_23_loop[], pl05_own_25[], pl05_own_25_loop[], pl05_own_26[], pl05_own_26_loop[],
	pl05_own_27[], pl05_own_27_loop[], pl05_own_28[], pl05_own_28_loop[], pl05_own_39[], pl05_own_39_loop[],
	pl05_own_40[], pl05_own_40_loop[], pl05_own_41[], pl05_own_41_loop[], pl05_own_30[], pl05_own_30_loop[],
	pl05_own_32[], pl05_own_32_loop[], pl05_own_33[], pl05_own_33_loop[], pl05_own_34[], pl05_own_34_loop[],
	pl05_own_31[], pl05_own_31_loop[], pl05_atck_55[], pl05_atck_56[], pl05_atck_56_loop[], pl05_own_09[],
	pl05_own_09_loop[], pl05_own_10[], pl05_own_10_loop[], pl05_own_35[], pl05_own_35_loop[], pl05_own_36[],
	pl05_own_36_loop[], pl05_own_37[], pl05_own_37_loop[], pl05_own_38[], pl05_own_38_loop[], pl05_ef_00[],
	pl05_ef_01[], pl05_shot_20[], pl05_shot_20_loop[], pl05_shot_23[], pl05_shot_16[], pl05_shot_16_loop[],
	pl05_shot_12[], pl05_shot_12_loop[], pl05_shot_15[], pl05_shot_00[], pl05_shot_00_loop[], pl05_shot_01[],
	pl05_shot_01_loop[], pl05_shot_02[], pl05_shot_02_loop[], pl05_shot_03[], pl05_shot_04[],
	pl05_shot_04_loop[], pl05_shot_05[], pl05_shot_05_loop[], pl05_shot_06[], pl05_shot_06_loop[],
	pl05_shot_07[], pl05_shot_24[], pl05_shot_08[], pl05_shot_08_loop[], pl05_shot_09[], pl05_shot_09_loop[],
	pl05_shot_10[], pl05_shot_10_loop[], pl05_shot_11[];
extern const Sint32 *const pl05_unk_04[], *const pl05_nml_tbl[], *const pl05_atck_tbl[], *const pl05_own_tbl[],
	*const pl05_dm_tbl[], *const pl05_ef_tbl[], *const pl05_shot_tbl[];
extern const Sint32 *const *const pl05_grp_tbl[];
extern const void *const pl05_char_head[];

const void *const pl05_char_head[] = {
	pl05_grp_tbl, pl05_unk_04, pl05_shot_tbl, pl05_ef_tbl,
};

const Sint32 *const pl05_unk_04[] = {
	pl05_nml_54, pl05_nml_56, pl05_own_03, pl05_own_04, pl05_own_05, pl05_own_06,
	0,
};

const Sint32 *const *const pl05_grp_tbl[] = {
	pl05_nml_tbl, pl05_dm_tbl, pl05_own_tbl, pl05_atck_tbl, pl05_nml_tbl, pl05_dm_tbl,
	pl05_own_tbl, pl05_atck_tbl, pl05_nml_tbl, pl05_dm_tbl, pl05_own_tbl, pl05_atck_tbl,
};

const Sint32 *const pl05_nml_tbl[] = {
	pl05_nml_00, pl05_nml_01, pl05_nml_02, pl05_nml_03, pl05_nml_04, pl05_nml_05,
	pl05_nml_06, pl05_nml_07, pl05_nml_08, pl05_nml_09, pl05_nml_10, pl05_nml_11,
	pl05_nml_12, pl05_nml_13, pl05_nml_14, pl05_nml_15, pl05_nml_16, pl05_nml_17,
	pl05_nml_18, pl05_nml_19, pl05_nml_20, pl05_nml_21, pl05_nml_22, pl05_nml_23,
	pl05_nml_24, pl05_nml_25, pl05_nml_26, pl05_nml_27, pl05_nml_28, pl05_nml_29,
	pl05_nml_30, pl05_nml_31, pl05_nml_32, pl05_nml_33, pl05_nml_34, pl05_nml_35,
	pl05_nml_36, pl05_nml_37, pl05_nml_38, pl05_nml_39, pl05_nml_40, pl05_nml_02,
	pl05_nml_42, pl05_nml_42, pl05_nml_44, pl05_nml_45, pl05_nml_46, pl05_nml_47,
	pl05_nml_48, pl05_nml_44, pl05_nml_00, pl05_nml_51, pl05_nml_52, pl05_nml_52,
	pl05_nml_54, pl05_nml_55, pl05_nml_56, pl05_nml_56, pl05_nml_55, pl05_nml_55,
	pl05_nml_00, pl05_nml_61, pl05_nml_62, pl05_nml_00, pl05_nml_64, pl05_nml_65,
	pl05_nml_66, pl05_nml_67, pl05_nml_68, pl05_nml_69, pl05_nml_70, pl05_nml_71,
	pl05_nml_72, pl05_nml_00, pl05_nml_00, pl05_nml_00, pl05_nml_00, pl05_nml_00,
	pl05_nml_00, pl05_nml_00, pl05_nml_80, 0,
};

const Sint32 *const pl05_atck_tbl[] = {
	pl05_atck_00, pl05_atck_01, pl05_atck_02, pl05_atck_03, pl05_atck_04, pl05_atck_05,
	pl05_atck_06, pl05_atck_07, pl05_atck_08, pl05_atck_09, pl05_atck_10, pl05_atck_11,
	pl05_atck_12, pl05_atck_13, pl05_atck_14, pl05_atck_15, pl05_atck_16, pl05_atck_17,
	pl05_atck_18, pl05_atck_19, pl05_atck_20, pl05_atck_21, pl05_atck_22, pl05_atck_23,
	pl05_atck_24, pl05_atck_25, pl05_atck_26, pl05_atck_27, pl05_atck_28, pl05_atck_29,
	pl05_atck_30, pl05_atck_31, pl05_atck_32, pl05_atck_33, pl05_atck_34, pl05_atck_35,
	pl05_atck_36, pl05_atck_37, pl05_atck_38, pl05_atck_39, pl05_atck_40, pl05_atck_41,
	pl05_atck_42, pl05_atck_43, pl05_atck_44, pl05_atck_45, pl05_atck_46, pl05_atck_47,
	pl05_atck_48, pl05_atck_49, pl05_atck_50, pl05_atck_51, pl05_atck_52, pl05_atck_53,
	pl05_atck_54, pl05_atck_55, pl05_atck_56, pl05_atck_00, 0,
};

const Sint32 *const pl05_own_tbl[] = {
	pl05_nml_54, pl05_nml_56, pl05_own_02, pl05_own_03, pl05_own_04, pl05_own_05,
	pl05_own_06, pl05_own_07, pl05_own_08, pl05_own_09, pl05_own_10, pl05_own_11,
	pl05_own_12, pl05_own_13, pl05_own_14, pl05_own_15, pl05_own_16, pl05_own_17,
	pl05_own_18, pl05_own_19, pl05_own_20, pl05_own_21, pl05_own_22, pl05_own_23,
	pl05_own_24, pl05_own_25, pl05_own_26, pl05_own_27, pl05_own_28, pl05_nml_00,
	pl05_own_30, pl05_own_31, pl05_own_32, pl05_own_33, pl05_own_34, pl05_own_35,
	pl05_own_36, pl05_own_37, pl05_own_38, pl05_own_39, pl05_own_40, pl05_own_41,
	pl05_own_42, pl05_own_43, pl05_nml_17, pl05_own_45, pl05_own_46, 0,
};

const Sint32 *const pl05_dm_tbl[] = {
	pl05_dm_00, pl05_dm_01, pl05_dm_02, pl05_dm_03, pl05_dm_04, pl05_dm_05,
	pl05_dm_06, pl05_dm_07, pl05_dm_08, pl05_dm_09, pl05_nml_21, pl05_nml_22,
	pl05_nml_23, pl05_nml_24, pl05_nml_25, pl05_nml_26, pl05_nml_27, pl05_nml_28,
	pl05_nml_29, pl05_dm_19, pl05_dm_20, pl05_dm_21, pl05_dm_22, pl05_dm_23,
	pl05_dm_24, pl05_dm_25, pl05_dm_26, pl05_dm_27, pl05_dm_19, pl05_dm_21,
	pl05_dm_30, pl05_dm_31, pl05_dm_32, pl05_dm_33, pl05_dm_34, pl05_dm_35,
	pl05_dm_36, pl05_dm_37, pl05_dm_37, pl05_dm_39, pl05_dm_39, pl05_dm_41,
	pl05_dm_42, pl05_nml_52, pl05_dm_44, pl05_dm_45, pl05_dm_46, pl05_dm_47,
	pl05_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl05_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl05_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl05_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   206,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl05_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl05_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl05_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   206,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl05_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   205,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   206,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl05_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl05_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   239,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   240,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   206,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl05_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set; own 44: pl05_sp33 */
const Sint32 pl05_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl05_nml_18[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl05_nml_51[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl05_nml_19[] = {
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl05_nml_20[] = {
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl05_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl05_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl05_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   267, 0x143b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_37_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_37_loop ),
};

/* nml 38: rate_run1 */
const Sint32 pl05_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,   266, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl05_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_33_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_33_loop ),
};

/* nml 35: rate_dash2 */
const Sint32 pl05_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl05_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl05_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl05_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl05_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl05_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl05_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl05_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl05_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_29_loop ),
};

const Sint32 pl05_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   363,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   362,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl05_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl05_nml_70[] = {
	CG_FRAME(     6,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl05_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   318,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   318,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   318,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl05_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   328,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   328,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   328,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl05_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   364,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   366,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl05_nml_62[] = {
	CG_FRAME(     1,          0,    0,    1,   574,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1, 0x302a,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   574,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -64,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   574, 0x302b,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   475,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   475,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   474,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   474,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   474,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    -1,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_62_loop ),
};

const Sint32 pl05_dm_30[] = {
	CG_FRAME(     3,          0,    0,    0,   294,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   297,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_30 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl05_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   294,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_31 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl05_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,   295,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   296,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   294,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_31 ),
};

/* nml 36: pl05_app_int */
const Sint32 pl05_nml_36[] = {
	CG_FRAME(    12,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_36_loop ),
};

/* nml 80: pl05_app_int */
const Sint32 pl05_nml_80[] = {
	CG_FRAME(     2,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   349, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_80_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_80_loop ),
};

/* nml 44: type0_win (44 + type), type1_win (44 + type) */
const Sint32 pl05_nml_44[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224, 0x3012,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   326,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   327,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_44_loop ),
};

const Sint32 pl05_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    1,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_45_loop ),
};

const Sint32 pl05_nml_46[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0x3013,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   328,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   329,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_46_loop ),
};

const Sint32 pl05_nml_48[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_48_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   326,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   327,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_48_loop ),
};

const Sint32 pl05_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   330, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_47 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl05_nml_42[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_42 ),
};

const Sint32 pl05_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   196,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_unused_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl05_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl05_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

const Sint32 pl05_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   551,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   553,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   554,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   555,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   556,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   591,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_00 ),
};

const Sint32 pl05_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   550,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_01_loop ),
};

const Sint32 pl05_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   551,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   552,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   550,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl05_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   552,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   553,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   550,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_03_loop ),
};

const Sint32 pl05_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   554,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   554,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_04_loop ),
};

const Sint32 pl05_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   555,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   556,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   554,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl05_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   556,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   557,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   556,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   554,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_06_loop ),
};

const Sint32 pl05_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   559,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   559,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_07_loop ),
};

const Sint32 pl05_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   560,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   561,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   559,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_08_loop ),
};

const Sint32 pl05_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   561,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   562,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   561,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   559,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_09_loop ),
};

const Sint32 pl05_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   556,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl05_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   568,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl05_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   569,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl05_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl05_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   573,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl05_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   574,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl05_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   575,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl05_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   576,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl05_dm_27 ),
};

const Sint32 pl05_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   558,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl05_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   570,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl05_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl05_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   304,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl05_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   316,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl05_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   619,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   620,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   565,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   570,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_23_loop ),
};

const Sint32 pl05_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   564,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   563,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl05_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   567,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl05_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   568,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl05_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   569,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl05_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   570,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl05_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   571,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl05_dm_42 ),
};

const Sint32 pl05_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   568,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl05_dm_26[] = {
	CG_FRAME(    10,          0,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl05_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl05_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   594,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   595,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   596, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   597,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   598,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   599,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   601,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   602,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   603,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl05_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   594,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   595,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   596, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   597,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   598,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   599,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   601,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   602,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   603,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_48_loop ),
};

const Sint32 pl05_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x1120,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  96,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  96,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   381,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   437,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   438,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   439,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1221,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,  57,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_05[] = {
	CG_FRAME(     1,          0,    0,    0,   437,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   439,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385, 0x1322,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,  58,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   440,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391, 0x1123,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   390,     -1,  60,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   445,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   448, 0x1224,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   447,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   447,     -1,  61,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   448,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   393,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397, 0x1325,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   397,     -1,  63,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458, 0x1120,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,  67,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458, 0x1221,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,  67,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_32[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458, 0x1322,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,  67,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   459,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   457,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  23,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_16[] = {
	CG_FRAME(     3,          4,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  23,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  23,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   408,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_39[] = {
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  25,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x1120,  26,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   411,     -1,  26,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  25,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  25,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_39_loop ),
};

const Sint32 pl05_atck_40[] = {
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  86,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454,     -1,  34,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x1221,  35,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   452,     -1,  35,   24,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  34,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   454,     -1,  34,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  86,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_40_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_40_loop ),
};

const Sint32 pl05_atck_41[] = {
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  28,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414, 0x1322,  29,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  29,   25,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  28,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  28,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_41_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_41_loop ),
};

const Sint32 pl05_atck_42[] = {
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  30,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1123,  31,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   419,     -1,  31,   26,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  30,    0,   3,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,  30,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_42_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_42_loop ),
};

const Sint32 pl05_atck_43[] = {
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,  30,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1224,  32,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  32,   27,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1,  30,    0,   3,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  30,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_43_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_43_loop ),
};

const Sint32 pl05_atck_44[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  24,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426, 0x1325,  33,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,  33,   28,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,  24,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,  24,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_44_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_44_loop ),
};

const Sint32 pl05_atck_45[] = {
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  25,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x1120,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   411,     -1,  27,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  25,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  25,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_45_loop ),
};

const Sint32 pl05_atck_46[] = {
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  86,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454,     -1,  34,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x1221,  35,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   452,     -1,  35,   30,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  34,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   454,     -1,  34,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  86,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_46_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_46_loop ),
};

const Sint32 pl05_atck_47[] = {
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  36,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414, 0x1322,  37,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  37,   31,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  36,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  36,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_47_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_47_loop ),
};

const Sint32 pl05_atck_48[] = {
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  30,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1123,  31,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   419,     -1,  31,   32,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  30,    0,   3,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,  30,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_48_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_48_loop ),
};

const Sint32 pl05_atck_49[] = {
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,  30,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1224,  32,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  32,   33,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1,  30,    0,   3,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  30,    0,   3,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_49_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_49_loop ),
};

const Sint32 pl05_atck_50[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  24,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426, 0x1325,  33,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,  33,   34,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,  24,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,  24,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_50_loop ),
};

const Sint32 pl05_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   367, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,  91,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   369,     -1,  19,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   431,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432, 0x1221,  19,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   433,     -1,  65,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,  65,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   466, 0x1322,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,  19,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   372,     -1,  19,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   373,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,  20,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,  20,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_08[] = {
	CG_FRAME(     3,          4,    0,    0,   435,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  21,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   399,     -1,  21,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_10[] = {
	CG_FRAME(     2,          3,    0,    0,   374,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x1325,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  77,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  77,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  77,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  77,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   402, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,  68,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   402, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  68,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   402, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  68,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   410, 0x1120,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   413,     -1,  86,   50,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_18_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_18_loop ),
};

const Sint32 pl05_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   450,     -1,  86,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   451, 0x1221,  86,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   454,     -1,  38,   51,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  86,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_19_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_19_loop ),
};

const Sint32 pl05_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   410, 0x1322,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,  39,   52,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_20_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_20_loop ),
};

const Sint32 pl05_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418, 0x1123,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   421,     -1,  40,   53,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_21_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_21_loop ),
};

const Sint32 pl05_atck_22[] = {
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418,     -1,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421, 0x1224,  40,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   421,     -1,  40,   54,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_22_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_22_loop ),
};

const Sint32 pl05_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425, 0x1325,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,  41,   55,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_23_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_23_loop ),
};

const Sint32 pl05_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   410, 0x1120,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   413,     -1,  86,   56,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_24_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_24_loop ),
};

const Sint32 pl05_atck_25[] = {
	CG_FRAME(     3,          0,    0,    0,   450,     -1,  86,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   451, 0x1221,  86,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   454,     -1,  38,   57,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  86,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  86,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_25_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_25_loop ),
};

const Sint32 pl05_atck_26[] = {
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   410, 0x1322,  86,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,  39,   58,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  86,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  86,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_26_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_26_loop ),
};

const Sint32 pl05_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418, 0x1123,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   421,     -1,  40,   59,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_27_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_27_loop ),
};

const Sint32 pl05_atck_28[] = {
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x1224,  86,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   421,     -1,  40,   60,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  86,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  86,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_28_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_28_loop ),
};

const Sint32 pl05_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425, 0x1325,  86,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,  41,   61,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  86,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_29_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   224,     -1,  86,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_29_loop ),
};

const Sint32 pl05_atck_33[] = {
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_33_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   462,     -1,  69,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   463,     -1,  69,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_33_loop ),
};

/* atck 36: pl05_sit_k02 (36 + atck_level) */
const Sint32 pl05_atck_36[] = {
	CG_FRAME(     1,          0,    0,    0,   462,     -1,  69,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_36_loop ),
};

const Sint32 pl05_atck_34[] = {
	CG_FRAME(     3,          3,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_34_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   462,     -1,  69,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   463,     -1,  69,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_34_loop ),
};

const Sint32 pl05_atck_37[] = {
	CG_FRAME(     1,          0,    0,    0,   462,     -1,  69,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_37_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_37_loop ),
};

const Sint32 pl05_atck_35[] = {
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_35_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   462,     -1,  69,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   463,     -1,  69,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_35_loop ),
};

const Sint32 pl05_atck_38[] = {
	CG_FRAME(     1,          0,    0,    0,   462,     -1,  69,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_38_loop ),
};

/* own 45: pl05_spd0 */
const Sint32 pl05_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,   405,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461, 0x1430,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_45_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   462,     -1,  69,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   463,     -1,  69,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_45_loop ),
};

/* own 46: pl05_spd1 */
const Sint32 pl05_own_46[] = {
	CG_FRAME(     1,          0,    0,    0,   462,     -1,  69,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_46_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_46_loop ),
};

const Sint32 pl05_own_24[] = {
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   462,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_24_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   462,     -1,  69,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   463,     -1,  69,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_24_loop ),
};

const Sint32 pl05_atck_51[] = {
	CG_FRAME(     6,          0,    0,    1,   230, 0x300a,  86,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   546, 0x1022,  70,    0,   0,    50,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_51_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  70,   62,   0,    50,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  70,   62,   0,    51,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  70,   62,   0,    52,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   549,     -1,  70,   62,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_51_loop ),
};

const Sint32 pl05_atck_52[] = {
	CG_FRAME(     6,          0,    0,    0,   234, 0x300c,  86,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542, 0x1025,  71,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_52_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  71,   63,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  71,   63,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  71,   63,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   545,     -1,  71,   63,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_52_loop ),
};

const Sint32 pl05_atck_53[] = {
	CG_FRAME(     6,          0,    0,    1,   234, 0x300c,  86,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   538, 0x1025,  72,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_53_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  72,   64,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  72,   64,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  72,   64,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   541,     -1,  72,   64,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_53_loop ),
};

const Sint32 pl05_atck_54[] = {
	CG_FRAME(     6,          0,    0,    0,   234, 0x300c,  86,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   534, 0x1025,  73,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_54_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   534,     -1,  73,   65,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  73,   65,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  73,   65,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   537,     -1,  73,   65,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_54_loop ),
};

/* nml 71: sake_atck_set */
const Sint32 pl05_nml_71[] = {
	CG_FRAME(     1,          0,    0,    0,   437,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   438,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   439,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1221,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,  57,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl05_nml_72[] = {
	CG_FRAME(     3,          4,    0,    0,   435,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  21,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   399,     -1,  21,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 7: pl05_sp30, pl05_sp70 */
const Sint32 pl05_own_07[] = {
	CG_FRAME(     2,          0,    0,   -1,   223, 0x301c,   0,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   224, 0x302a,   0,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   225,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   226,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   474,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   476,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   477,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   478,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   479,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   480,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   481,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    4,    -1,     -1,   0,    0,   3,     0,   0,     0,   0,      198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_07_loop ),
};

/* own 8: pl05_sp32 */
const Sint32 pl05_own_08[] = {
	CG_FRAME(     1,          0,    0,    4,   479,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   480, 0x302b,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   481,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   478,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   477,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   476,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   474,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   224,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   224,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_08_loop ),
};

/* own 11: pl05_sp00 (11 + atck_level) */
const Sint32 pl05_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   465, 0x3018,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,    0,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_11_loop ),
};

const Sint32 pl05_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   465, 0x3018,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_12_loop ),
};

const Sint32 pl05_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   465, 0x3018,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    37,          0,    0,    0,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_13_loop ),
};

/* own 14: pl05_sp10 (14 + atck_level) */
const Sint32 pl05_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465, 0x3019,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_14_loop ),
};

const Sint32 pl05_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465, 0x3019,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_15_loop ),
};

const Sint32 pl05_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465, 0x3019,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  82,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   467,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_16_loop ),
};

/* own 17: pl05_sp12 */
const Sint32 pl05_own_17[] = {
	CG_FRAME(     7,          0,    0,    0,   468,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_17_loop ),
};

/* own 18: pl05_sp20 (18 + atck_level) */
const Sint32 pl05_own_18[] = {
	CG_FRAME(     6,          0,    0,    0,   469,     -1,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470, 0x301a,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  85,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_18_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_18_loop ),
};

const Sint32 pl05_own_19[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470, 0x301a,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  85,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_19_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_19_loop ),
};

const Sint32 pl05_own_20[] = {
	CG_FRAME(    10,          0,    0,    0,   469,     -1,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470, 0x301a,  84,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  85,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_20_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_20_loop ),
};

/* own 21: pl05_sp22 */
const Sint32 pl05_own_21[] = {
	CG_FRAME(     5,          0,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_21_loop ),
};

/* own 42: pl05_spa0 */
const Sint32 pl05_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   470,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  85,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_42_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_42_loop ),
};

/* own 43: pl05_spa4 */
const Sint32 pl05_own_43[] = {
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_43_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_43_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl05_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl05_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl05_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   279,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   282,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   288,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 4: pl05_catch0_0 */
const Sint32 pl05_own_04[] = {
	CG_FRAME(    12,          0,    0,    0,   518,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   520,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   521,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl05_own_04_loop[] = {
	CG_FRAME(    10,          0,    0,    1,   522, 0x301b,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   523,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   520,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   521,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_NEXT( pl05_own_04_loop ),
};

/* own 5: pl05_catch0_1 */
const Sint32 pl05_own_05[] = {
	CG_FRAME(     9,          0,    0,    0,   522,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   523,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   520,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   521,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   522, 0x301c,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   521,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
};

const Sint32 pl05_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   521,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_05_loop ),
};

/* own 6: pl05_P_nage0 */
const Sint32 pl05_own_06[] = {
	CG_FRAME(     8,          0,    0,    0,   518,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   519,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   512,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     7,          0,    5,    0,   513,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   514,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515, 0x300a,   0,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   516,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   517,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   517,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_06_loop ),
};

const Sint32 pl05_own_02[] = {
	CG_FRAME(     8,          0,    0,   -1,   567,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    3,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   568,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   577,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   578,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   579,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   580,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   581,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   479,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   480,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   481,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   478,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   477,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   476,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   474,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   225,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   224,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_02_loop ),
};

const Sint32 pl05_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   431,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   248,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_22_loop ),
};

const Sint32 pl05_own_23[] = {
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,   1,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_23_loop ),
};

/* own 25: pl05_sp60 */
const Sint32 pl05_own_25[] = {
	CG_FRAME(     3,          0,    0,    0,   464,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     8,          0,    0,    0,   466,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   466,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_25_loop ),
};

/* own 26: pl05_sp62 (26 + atck_level) */
const Sint32 pl05_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   487,     -1,   1,   70,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,   71,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,   72,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_26_loop ),
};

const Sint32 pl05_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   487,     -1,   1,   73,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,   74,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,   75,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   491,     -1,   1,   76,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   489,     -1,   1,   77,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   487,     -1,   1,   78,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,   79,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,   80,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_27_loop ),
};

const Sint32 pl05_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   487,     -1,   1,   81,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,   82,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,   83,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   491,     -1,   1,   84,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   489,     -1,   1,   85,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   487,     -1,   1,   86,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,   87,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,   88,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   491,     -1,   1,   89,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   489,     -1,   1,   90,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   487,     -1,   1,   91,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,   92,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,   93,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_28_loop ),
};

/* own 39: pl05_sp64 (39 + atck_level) */
const Sint32 pl05_own_39[] = {
	CG_FRAME(     6,          0,    0,    0,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_39_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_39_loop ),
};

const Sint32 pl05_own_40[] = {
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_40_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_40_loop ),
};

const Sint32 pl05_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_41_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_41_loop ),
};

const Sint32 pl05_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   237,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   325,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    0,   318,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   228,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   229,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   230,     -1,  87,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   231,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   232,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   233,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_30_loop ),
};

const Sint32 pl05_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
};

const Sint32 pl05_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   495,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_NEXT( pl05_own_32_loop ),
};

const Sint32 pl05_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl05_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   497,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   503,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   506,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_NEXT( pl05_own_33_loop ),
};

const Sint32 pl05_own_34[] = {
	CG_FRAME(     4,          0,    0,    1,   503,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  43,    0,   3,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,  43,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_34_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_34_loop ),
};

const Sint32 pl05_own_31[] = {
	CG_FRAME(     6,          0,    0,    0,   234,     -1,  43,    0,   3,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_31_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_31_loop ),
};

const Sint32 pl05_atck_55[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_55 ),
};

const Sint32 pl05_atck_56[] = {
	CG_FRAME(     8,          0,    0,    1,   367,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,   1,   66,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     8,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl05_atck_56_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl05_atck_56_loop ),
};

/* own 9: pl05_sp40 */
const Sint32 pl05_own_09[] = {
	CG_FRAME(     8,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_09_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_09_loop ),
};

/* own 10: pl05_sp50 */
const Sint32 pl05_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  78,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0x3010,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_10_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   328,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   329,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_10_loop ),
};

/* own 35: pl05_sp90 */
const Sint32 pl05_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   482,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   483,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  76,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   486,     -1,  76,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_35_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   486,     -1,  76,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_35_loop ),
};

/* own 36: pl05_sp94 */
const Sint32 pl05_own_36[] = {
	CG_FRAME(    16,          0,    0,    0,   486,     -1,  76,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_36_loop ),
};

/* own 37: pl05_sp80 */
const Sint32 pl05_own_37[] = {
	CG_FRAME(     3,          0,    0,    0,   507,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   508,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  83,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   510,     -1,  88,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   511,     -1,  88,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_37_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   511,     -1,  88,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_37_loop ),
};

/* own 38: pl05_sp84 */
const Sint32 pl05_own_38[] = {
	CG_FRAME(    16,          0,    0,    0,   511,     -1,  88,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_38_loop ),
};

const Sint32 *const pl05_ef_tbl[] = {
	pl05_ef_00, pl05_ef_01, 0,
};

const Sint32 pl05_ef_00[] = {
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   8,    0,   0,     0, 115,     0,  -1,      255,     8,     64,    0,     1 ),
	CG_FRAME(   116,          0,   -1,   -1,     8, 0x0000, 114,    0, 255,    -1,  86,     0,   2,        0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     8, 0x0000, 115,    0, 255,    -1,  86,     0,   2,        0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0, 16392, 0x0100, 116,    0, 255,    -1,  86,     0,   2,        0,     0,      0,    0,     0 ),
	0x00000000,
};

const Sint32 pl05_ef_01[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    55,     -1 ),
};

const Sint32 *const pl05_shot_tbl[] = {
	pl05_shot_00, pl05_shot_01, pl05_shot_02, pl05_shot_03, pl05_shot_04, pl05_shot_05,
	pl05_shot_06, pl05_shot_07, pl05_shot_08, pl05_shot_09, pl05_shot_10, pl05_shot_11,
	pl05_shot_12, pl05_shot_12, pl05_shot_12, pl05_shot_15, pl05_shot_16, pl05_shot_16,
	pl05_shot_16, pl05_shot_11, pl05_shot_20, pl05_shot_20, pl05_shot_20, pl05_shot_23,
	pl05_shot_24, 0,
};

const Sint32 pl05_shot_20[] = {
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   152,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   153,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   154,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   155,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   156,     -1,   2,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   157,     -1,   2,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   158,     -1,   2,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_20_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   159,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   160,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   161,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   162,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   163,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   164,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   165,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   166,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   167,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   173,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   174,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_20_loop ),
};

const Sint32 pl05_shot_23[] = {
	CG_FRAME(     1,          0,    0,    0,   175,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   176,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   177,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   178,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   179,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   180,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   181,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   182,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   183,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_16[] = {
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_16_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    90,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    91,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    98,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    99,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   100,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   101,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   102,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_16_loop ),
};

const Sint32 pl05_shot_12[] = {
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   6,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,   6,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   6,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_12_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   127,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   128,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   129,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   130,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   131,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   132,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   133,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   134,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   135,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   136,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   139,     -1,   7,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_12_loop ),
};

const Sint32 pl05_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   142,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   143,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   144,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   145,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   147,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   149,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   150,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_00_loop ),
};

const Sint32 pl05_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_01_loop ),
};

const Sint32 pl05_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_02_loop ),
};

const Sint32 pl05_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_04_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    68,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_04_loop ),
};

const Sint32 pl05_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_05_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    68,     -1,   3,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_05_loop ),
};

const Sint32 pl05_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_06_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    68,     -1,   3,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_06_loop ),
};

const Sint32 pl05_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_24[] = {
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    36,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    37,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    38,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    39,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   4,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   4,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_08_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    90,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    91,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    98,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    99,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   100,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   101,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   102,     -1,   5,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_08_loop ),
};

const Sint32 pl05_shot_09[] = {
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   4,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   4,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_09_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    90,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    91,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    98,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    99,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   100,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   101,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   102,     -1,   5,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_09_loop ),
};

const Sint32 pl05_shot_10[] = {
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   4,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   4,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_10_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    90,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    91,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    98,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    99,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   100,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   101,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   102,     -1,   5,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_10_loop ),
};

const Sint32 pl05_shot_11[] = {
	CG_FRAME(     1,          0,    0,    0,   103,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   104,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   111,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   112,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   113,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

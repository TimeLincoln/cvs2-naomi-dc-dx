/* Raiden (fighter 24): the animations, PL18_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl18_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl18_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl18.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl18_GROUP_tbl     a group's animations
   pl18_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl18_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl18_shot_NN, pl18_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl18_unused_NN     frames that nothing reaches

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

extern const Sint32 pl18_nml_00[], pl18_nml_01[], pl18_nml_02[], pl18_nml_03[], pl18_nml_04[], pl18_nml_05[],
	pl18_nml_06[], pl18_nml_06_loop[], pl18_nml_07[], pl18_nml_08[], pl18_nml_09[], pl18_nml_09_loop[],
	pl18_nml_10[], pl18_nml_11[], pl18_nml_12[], pl18_nml_12_loop[], pl18_nml_13[], pl18_nml_14[],
	pl18_nml_15[], pl18_nml_15_loop[], pl18_nml_16[], pl18_nml_16_loop[], pl18_nml_17[], pl18_nml_17_loop[],
	pl18_nml_18[], pl18_nml_51[], pl18_nml_21[], pl18_nml_22[], pl18_nml_23[], pl18_nml_23_loop[],
	pl18_nml_24[], pl18_nml_25[], pl18_nml_26[], pl18_nml_26_loop[], pl18_nml_27[], pl18_nml_28[],
	pl18_nml_29[], pl18_nml_29_loop[], pl18_nml_64[], pl18_nml_65[], pl18_nml_66[], pl18_nml_62[],
	pl18_nml_62_loop[], pl18_nml_32[], pl18_nml_34[], pl18_nml_37[], pl18_nml_38[], pl18_nml_33[],
	pl18_nml_35[], pl18_nml_69[], pl18_nml_70[], pl18_nml_67[], pl18_nml_68[], pl18_nml_30[],
	pl18_nml_30_loop[], pl18_nml_31[], pl18_nml_31_loop[], pl18_nml_36[], pl18_nml_36_loop[], pl18_nml_80[],
	pl18_nml_80_loop[], pl18_nml_81[], pl18_nml_81_loop[], pl18_nml_44[], pl18_nml_44_loop[], pl18_nml_45[],
	pl18_nml_45_loop[], pl18_nml_46[], pl18_nml_46_loop[], pl18_nml_39[], pl18_nml_39_loop[], pl18_nml_40[],
	pl18_nml_42[], pl18_nml_42_loop[], pl18_nml_50[], pl18_dm_00[], pl18_dm_01[], pl18_dm_01_loop[],
	pl18_dm_02[], pl18_dm_02_loop[], pl18_dm_03[], pl18_dm_03_loop[], pl18_dm_04[], pl18_dm_04_loop[],
	pl18_dm_05[], pl18_dm_05_loop[], pl18_dm_06[], pl18_dm_06_loop[], pl18_dm_07[], pl18_dm_07_loop[],
	pl18_dm_08[], pl18_dm_08_loop[], pl18_dm_09[], pl18_dm_09_loop[], pl18_dm_34[], pl18_dm_19[],
	pl18_dm_19_loop[], pl18_dm_20[], pl18_dm_20_loop[], pl18_dm_21[], pl18_dm_22[], pl18_dm_27[], pl18_dm_32[],
	pl18_dm_32_loop[], pl18_dm_33[], pl18_dm_33_loop[], pl18_nml_61[], pl18_nml_52[], pl18_dm_44[],
	pl18_dm_35[], pl18_dm_45[], pl18_dm_23[], pl18_dm_23_loop[], pl18_dm_46[], pl18_dm_36[], pl18_dm_37[],
	pl18_dm_39[], pl18_dm_41[], pl18_dm_42[], pl18_dm_24[], pl18_dm_24_loop[], pl18_dm_26[], pl18_dm_25[],
	pl18_dm_25_loop[], pl18_dm_47[], pl18_dm_47_loop[], pl18_dm_48[], pl18_dm_48_loop[], pl18_atck_00[],
	pl18_atck_02[], pl18_atck_03[], pl18_nml_71[], pl18_atck_04[], pl18_atck_05[], pl18_atck_06[],
	pl18_atck_07[], pl18_atck_08[], pl18_atck_09[], pl18_atck_31[], pl18_atck_10[], pl18_atck_12[],
	pl18_atck_13[], pl18_atck_14[], pl18_atck_15[], pl18_atck_16[], pl18_atck_17[], pl18_atck_18[],
	pl18_atck_24[], pl18_atck_19[], pl18_atck_20[], pl18_atck_26[], pl18_atck_21[], pl18_atck_27[],
	pl18_atck_22[], pl18_atck_23[], pl18_atck_29[], pl18_atck_30[], pl18_own_54[], pl18_own_07[],
	pl18_own_07_loop[], pl18_own_08[], pl18_own_08_loop[], pl18_own_09[], pl18_own_09_loop[], pl18_own_10[],
	pl18_own_00[], pl18_own_59[], pl18_own_01[], pl18_own_60[], pl18_own_02[], pl18_own_61[], pl18_own_03[],
	pl18_own_56[], pl18_own_04[], pl18_own_05[], pl18_nml_54[], pl18_nml_55[], pl18_nml_56[], pl18_own_40[],
	pl18_own_39[], pl18_own_52[], pl18_own_52_loop[], pl18_own_53[], pl18_own_53_loop[], pl18_own_46[],
	pl18_own_47[], pl18_own_48[], pl18_own_62[], pl18_own_13[], pl18_own_13_loop[], pl18_own_14[],
	pl18_own_14_loop[], pl18_own_15[], pl18_own_15_loop[], pl18_own_16[], pl18_own_16_loop[], pl18_own_17[],
	pl18_own_17_loop[], pl18_own_71[], pl18_own_71_loop[], pl18_own_18[], pl18_own_18_loop[], pl18_own_19[],
	pl18_own_19_loop[], pl18_own_20[], pl18_own_20_loop[], pl18_own_21[], pl18_own_21_loop[], pl18_own_63[],
	pl18_own_63_loop[], pl18_own_64[], pl18_own_64_loop[], pl18_own_65[], pl18_own_66[], pl18_own_67[],
	pl18_own_22[], pl18_own_23[], pl18_own_24[], pl18_own_25[], pl18_own_68[], pl18_own_69[], pl18_own_70[],
	pl18_own_50[], pl18_own_51[], pl18_own_51_loop[], pl18_own_28[], pl18_own_28_loop[], pl18_own_29[],
	pl18_own_30[], pl18_own_31[], pl18_own_32[], pl18_own_33[], pl18_own_34[], pl18_own_37[], pl18_own_38[],
	pl18_own_38_loop[], pl18_own_06[], pl18_own_06_loop[], pl18_own_41[], pl18_own_42[], pl18_own_43[],
	pl18_own_44[], pl18_own_45[], pl18_nml_72[], pl18_shot_00[], pl18_shot_00_loop[], pl18_shot_01[],
	pl18_shot_01_loop[], pl18_shot_02[], pl18_shot_02_loop[], pl18_shot_03[], pl18_ef_00[], pl18_ef_02[],
	pl18_ef_03[], pl18_ef_04[], pl18_ef_05[], pl18_ef_06[], pl18_ef_07[], pl18_ef_08[], pl18_ef_09[];
extern const Sint32 *const pl18_unk_04[], *const pl18_nml_tbl[], *const pl18_own_tbl[], *const pl18_atck_tbl[],
	*const pl18_dm_tbl[], *const pl18_shot_tbl[], *const pl18_ef_tbl[];
extern const Sint32 *const *const pl18_grp_tbl[];
extern const void *const pl18_char_head[];

const void *const pl18_char_head[] = {
	pl18_grp_tbl, pl18_unk_04, pl18_shot_tbl, pl18_ef_tbl,
};

const Sint32 *const pl18_unk_04[] = {
	pl18_nml_54, pl18_nml_56, pl18_own_52, pl18_own_53, pl18_own_50, pl18_own_41,
	pl18_own_42, pl18_own_43, pl18_own_44, pl18_own_45, pl18_own_38, pl18_own_47,
	pl18_own_28, pl18_own_29, pl18_own_25, 0,
};

const Sint32 *const *const pl18_grp_tbl[] = {
	pl18_nml_tbl, pl18_dm_tbl, pl18_own_tbl, pl18_atck_tbl, pl18_nml_tbl, pl18_dm_tbl,
	pl18_own_tbl, pl18_atck_tbl, pl18_nml_tbl, pl18_dm_tbl, pl18_own_tbl, pl18_atck_tbl,
};

const Sint32 *const pl18_nml_tbl[] = {
	pl18_nml_00, pl18_nml_01, pl18_nml_02, pl18_nml_03, pl18_nml_04, pl18_nml_05,
	pl18_nml_06, pl18_nml_07, pl18_nml_08, pl18_nml_09, pl18_nml_10, pl18_nml_11,
	pl18_nml_12, pl18_nml_13, pl18_nml_14, pl18_nml_15, pl18_nml_16, pl18_nml_17,
	pl18_nml_18, pl18_nml_18, pl18_nml_18, pl18_nml_21, pl18_nml_22, pl18_nml_23,
	pl18_nml_24, pl18_nml_25, pl18_nml_26, pl18_nml_27, pl18_nml_28, pl18_nml_29,
	pl18_nml_30, pl18_nml_31, pl18_nml_32, pl18_nml_33, pl18_nml_34, pl18_nml_35,
	pl18_nml_36, pl18_nml_37, pl18_nml_38, pl18_nml_39, pl18_nml_40, pl18_nml_02,
	pl18_nml_42, pl18_nml_42, pl18_nml_44, pl18_nml_45, pl18_nml_46, pl18_nml_44,
	pl18_nml_45, pl18_nml_46, pl18_nml_50, pl18_nml_51, pl18_nml_52, pl18_nml_52,
	pl18_nml_54, pl18_nml_55, pl18_nml_56, pl18_nml_56, pl18_nml_50, pl18_nml_50,
	pl18_nml_00, pl18_nml_61, pl18_nml_62, pl18_nml_00, pl18_nml_64, pl18_nml_65,
	pl18_nml_66, pl18_nml_67, pl18_nml_68, pl18_nml_69, pl18_nml_70, pl18_nml_71,
	pl18_nml_72, pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00,
	pl18_nml_00, pl18_nml_00, pl18_nml_80, pl18_nml_81, 0,
};

const Sint32 *const pl18_own_tbl[] = {
	pl18_own_00, pl18_own_01, pl18_own_02, pl18_own_03, pl18_own_04, pl18_own_05,
	pl18_own_06, pl18_own_07, pl18_own_08, pl18_own_09, pl18_own_10, pl18_own_10,
	pl18_own_10, pl18_own_13, pl18_own_14, pl18_own_15, pl18_own_16, pl18_own_17,
	pl18_own_18, pl18_own_19, pl18_own_20, pl18_own_21, pl18_own_22, pl18_own_23,
	pl18_own_24, pl18_own_25, pl18_nml_54, pl18_nml_56, pl18_own_28, pl18_own_29,
	pl18_own_30, pl18_own_31, pl18_own_32, pl18_own_33, pl18_own_34, pl18_own_34,
	pl18_own_34, pl18_own_37, pl18_own_38, pl18_own_39, pl18_own_40, pl18_own_41,
	pl18_own_42, pl18_own_43, pl18_own_44, pl18_own_45, pl18_own_46, pl18_own_47,
	pl18_own_48, pl18_own_10, pl18_own_50, pl18_own_51, pl18_own_52, pl18_own_53,
	pl18_own_54, pl18_nml_00, pl18_own_56, pl18_own_56, pl18_own_56, pl18_own_59,
	pl18_own_60, pl18_own_61, pl18_own_62, pl18_own_63, pl18_own_64, pl18_own_65,
	pl18_own_66, pl18_own_67, pl18_own_68, pl18_own_69, pl18_own_70, pl18_own_71,
	0,
};

const Sint32 *const pl18_atck_tbl[] = {
	pl18_atck_00, pl18_atck_00, pl18_atck_02, pl18_atck_03, pl18_atck_04, pl18_atck_05,
	pl18_atck_06, pl18_atck_07, pl18_atck_08, pl18_atck_09, pl18_atck_10, pl18_atck_10,
	pl18_atck_12, pl18_atck_13, pl18_atck_14, pl18_atck_15, pl18_atck_16, pl18_atck_17,
	pl18_atck_18, pl18_atck_19, pl18_atck_20, pl18_atck_21, pl18_atck_22, pl18_atck_23,
	pl18_atck_24, pl18_atck_19, pl18_atck_26, pl18_atck_27, pl18_atck_22, pl18_atck_29,
	pl18_atck_30, pl18_atck_31, 0,
};

const Sint32 *const pl18_dm_tbl[] = {
	pl18_dm_00, pl18_dm_01, pl18_dm_02, pl18_dm_03, pl18_dm_04, pl18_dm_05,
	pl18_dm_06, pl18_dm_07, pl18_dm_08, pl18_dm_09, pl18_nml_21, pl18_nml_22,
	pl18_nml_23, pl18_nml_24, pl18_nml_25, pl18_nml_26, pl18_nml_27, pl18_nml_28,
	pl18_nml_29, pl18_dm_19, pl18_dm_20, pl18_dm_21, pl18_dm_22, pl18_dm_23,
	pl18_dm_24, pl18_dm_25, pl18_dm_26, pl18_dm_27, pl18_dm_19, pl18_dm_21,
	pl18_nml_30, pl18_nml_31, pl18_dm_32, pl18_dm_33, pl18_dm_34, pl18_dm_35,
	pl18_dm_36, pl18_dm_37, pl18_dm_37, pl18_dm_39, pl18_dm_39, pl18_dm_41,
	pl18_dm_42, pl18_nml_52, pl18_dm_44, pl18_dm_45, pl18_dm_46, pl18_dm_47,
	pl18_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl18_win0, pl18_appear1, vs04_appear3, pl18_sp67, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl18_nml_00[] = {
	CG_FRAME(    12,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl18_nml_01[] = {
	CG_FRAME(    12,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   101,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl18_nml_02[] = {
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl18_nml_03[] = {
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl18_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl18_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   125,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl18_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl18_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   130,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    96,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl18_nml_16[] = {
	CG_FRAME(     5,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_16_loop ),
};

/* nml 17: pl18_sp66, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl18_nml_17[] = {
	CG_FRAME(     1,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl18_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl18_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl18_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl18_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl18_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl18_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl18_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl18_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl18_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   243,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl18_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   243,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_29_loop ),
};

const Sint32 pl18_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   239,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   238,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   240,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   241,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   240,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl18_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   168,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl18_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl18_nml_34[] = {
	CG_FRAME(     5,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl18_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   145, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   147,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   150,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl18_nml_38[] = {
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   144,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 33: vs04_appear1, read1a, pl_bdash_set */
const Sint32 pl18_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: vs04_appear2, rate_dash2 */
const Sint32 pl18_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 69: max_start_set */
const Sint32 pl18_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl18_nml_70[] = {
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl18_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   246,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   246,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl18_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   440,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   440,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   440,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl18_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,   126,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   165,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl18_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_31_loop ),
};

/* nml 36: pl18_appear0 */
const Sint32 pl18_nml_36[] = {
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_36_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_36_loop ),
};

/* nml 80: pl18_appear0 */
const Sint32 pl18_nml_80[] = {
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   187, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_80_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_80_loop ),
};

/* nml 81: vs04_appear0 */
const Sint32 pl18_nml_81[] = {
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   226, 0xf001,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl18_nml_81_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl18_nml_81_loop ),
};

const Sint32 pl18_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   202, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   204, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_44_loop ),
};

const Sint32 pl18_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_45_loop[] = {
	CG_FRAME(    22,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_45_loop ),
};

const Sint32 pl18_nml_46[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_46_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl18_nml_39[] = {
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl18_nml_40[] = {
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl18_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_42_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_42_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl18_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

const Sint32 pl18_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   472,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   474,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   476,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   479,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   506,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   507,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   508,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   496,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   498,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   487,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   489,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   486,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   486,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_00 ),
};

const Sint32 pl18_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_01_loop ),
};

const Sint32 pl18_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl18_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   473,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   474,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   473,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_03_loop ),
};

const Sint32 pl18_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_04_loop ),
};

const Sint32 pl18_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl18_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   478,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_06_loop ),
};

const Sint32 pl18_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   480,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_07_loop ),
};

const Sint32 pl18_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   481,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   482,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   480,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_08_loop ),
};

const Sint32 pl18_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   483,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   480,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_09_loop ),
};

const Sint32 pl18_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl18_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl18_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl18_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl18_dm_20[] = {
	CG_FRAME(     2,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl18_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   496,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl18_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   497,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl18_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl18_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   498,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl18_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   133,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl18_dm_27 ),
};

const Sint32 pl18_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_32_loop ),
};

const Sint32 pl18_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl18_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   493,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl18_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl18_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   245,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl18_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   178,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl18_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   179,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   178,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   177,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   176,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl18_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   524,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   525,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_23_loop ),
};

const Sint32 pl18_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   485,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   498,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl18_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   490,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl18_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl18_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl18_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   493,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl18_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   494,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl18_dm_42 ),
};

const Sint32 pl18_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   491,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   500,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl18_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl18_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   134,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   135,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   136,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   125,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   125,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl18_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   510,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   511,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   512, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   513,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   514,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   516, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   518,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   519,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   521,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl18_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   510,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   511,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   512, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   513,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   514,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   516, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   518,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_48_loop ),
};

const Sint32 pl18_atck_00[] = {
	CG_FRAME(     1,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   270, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  28,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   274,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   274,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_02[] = {
	CG_FRAME(     1,          1,    0,    0,   336,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  49,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,  49,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  58,   95,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,  58,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl18_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  58,  109,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,  58,  109,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1322,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  60,  104,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,  60,  104,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1322,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  50,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  50,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   281,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   256, 0x1123,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,  31,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,  31,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284, 0x1123,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   285,     -1,  32,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,  32,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   284,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1224,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  62,   96,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   347,     -1,  62,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  57,   98,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   361,     -1,  57,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260, 0x1325,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  36,   62,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,  36,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   289,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   290, 0x1325,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   291,     -1,  45,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   292,     -1,  45,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   289,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294, 0x1120,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   295,     -1,  51,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   296,     -1,  51,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   297,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   297,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_13[] = {
	CG_FRAME(     2,          4,    0,    0,   365,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   368, 0x1221,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,  51,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  51,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   371,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   372,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   372,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   301, 0x1322,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,  51,  105,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,  51,  106,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   305,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   308,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310, 0x1123,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_16[] = {
	CG_FRAME(     3,          3,    0,    0,   309,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310, 0x1224,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,  39,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   312,     -1,  39,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314, 0x1325,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   316,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   312,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   313,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   317,     -1,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318, 0x1120,  41,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   319,     -1,  52,   13,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,  41,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   317,     -1,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318, 0x1120,  41,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   319,     -1,  52,   17,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,  41,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_19[] = {
	CG_FRAME(     5,          0,    0,    0,   317,     -1,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318, 0x1221,  41,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   319,     -1,  52,   36,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,  41,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   321,     -1,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  41,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  41,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324, 0x1322,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325,     -1,  41,   15,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   326,     -1,  41,   15,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   327,     -1,  41,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

const Sint32 pl18_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   321,     -1,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  41,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  41,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324, 0x1322,  41,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325,     -1,  41,   19,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   326,     -1,  41,   15,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   327,     -1,  41,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

const Sint32 pl18_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  41,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329, 0x1123,  41,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,  42,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   331,     -1,  42,   14,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  41,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,  41,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   118,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  41,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329, 0x1123,  41,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,  42,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   331,     -1,  42,   18,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  41,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,  41,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   118,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375, 0x1224,   3,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  63,   97,   4,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   377,     -1,  63,   97,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   378,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

const Sint32 pl18_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  41,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   332,     -1,  41,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333, 0x1325,  41,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,  43,   16,   0,    56,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  43,   16,   0,    56,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  41,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   119,     -1,  41,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   118,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  41,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   332,     -1,  41,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333, 0x1325,  41,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,  43,   16,   0,    56,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  43,   20,   0,    56,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  41,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   119,     -1,  41,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   118,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_30[] = {
	CG_FRAME(     5,          0,    0,    0,   469, 0x1322,  44,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   470,     -1,  44,   30,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   469,     -1,  44,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* own 54: pl18_spe0 */
const Sint32 pl18_own_54[] = {
	CG_FRAME(     1,          0,    0,    0,   350,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352, 0x1221,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  58,  107,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,  58,  107,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 7: pl18_sp30 (7 + atck_level) */
const Sint32 pl18_own_07[] = {
	CG_FRAME(     2,          0,    0,    0,   124, 0x3018,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   381,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   384,     -1,  47,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_07_loop ),
};

const Sint32 pl18_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,   124, 0x3018,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   381,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   384,     -1,  47,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_08_loop ),
};

const Sint32 pl18_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   124, 0x3018,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   381,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   384,     -1,  47,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_09_loop ),
};

/* own 10: pl18_sp32 (10 + atck_level); own 49: spc_level0, spc_level1, spc_level2 */
const Sint32 pl18_own_10[] = {
	CG_FRAME(     3,          0,    0,    0,   385,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_00[] = {
	CG_FRAME(     1,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x301a,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3028,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl18_sp02 (59 + atck_level) */
const Sint32 pl18_own_59[] = {
	CG_FRAME(     6,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_01[] = {
	CG_FRAME(     1,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x301a,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3028,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_60[] = {
	CG_FRAME(     6,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_02[] = {
	CG_FRAME(     1,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x301a,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3028,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_61[] = {
	CG_FRAME(     6,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl18_sp10 (3 + atck_level) */
const Sint32 pl18_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   450,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x301a,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 56: pl18_sp14 (56 + atck_level) */
const Sint32 pl18_own_56[] = {
	CG_FRAME(     8,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   396,     -1,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_04[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   450,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x301a,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_05[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   450,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x301a,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   394,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20; own 26: pl18_sp60 */
const Sint32 pl18_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   154,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   155,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   156,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl18_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21; own 27: pl18_sp93 */
const Sint32 pl18_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   158,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   159,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282, 0x3021,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 40: pl18_sp61, pl18_spa3 */
const Sint32 pl18_own_40[] = {
	CG_FRAME(     8,          0,    0,    0,   158,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   159,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282, 0x3021,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 39: pl18_spa0 */
const Sint32 pl18_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   155,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   156,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 52: pl18_K_nage0 */
const Sint32 pl18_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
};

const Sint32 pl18_own_52_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_NEXT( pl18_own_52_loop ),
};

/* own 53: pl18_K_nage1 */
const Sint32 pl18_own_53[] = {
	CG_FRAME(     5,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_53_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_53_loop ),
};

/* own 46: pl18_spc0 (46 + atck_level) */
const Sint32 pl18_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   337, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339, 0x1022,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  28,   72,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  28,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   277, 0x3009,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   278, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   279,     -1,  30,   73,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,  30,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   124,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   381,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,  47,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   337, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339, 0x1022,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  28,   88,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  28,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x3009,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   256, 0x1025,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   257,     -1,  31,   75,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,  31,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   270, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   24,    0,   271,     -1,  28,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   272,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   274,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   277, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   278, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   279,     -1,  30,   90,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  30,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   124,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   381,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,  47,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   337, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339, 0x1022,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  28,   91,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  28,   91,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255, 0x3009,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   256, 0x1025,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   257,     -1,  31,   92,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,  31,   92,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   270, 0x1022,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   271,     -1,  28,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   272,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   274,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   259, 0x3008,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   260, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   261,     -1,  34,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   262,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   263,     -1,  36,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,  36,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   265,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   277, 0x3009,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   278, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   279,     -1,  30,   94,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  30,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   124,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   381,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3019,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,  47,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_62[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_62 ),
};

/* own 13: pl18_sp40, pl18_sp40_em */
const Sint32 pl18_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_13_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   288,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_13_loop ),
};

/* own 14: pl18_sp41 (14 + atck_level) */
const Sint32 pl18_own_14[] = {
	CG_FRAME(     3,          0,    0,    0,   289, 0x143d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1025,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  45,   64,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   292,     -1,  45,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_14_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   292,     -1,  45,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_14_loop ),
};

const Sint32 pl18_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,   289, 0x143d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1025,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  45,   65,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   292,     -1,  45,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_15_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   292,     -1,  45,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_15_loop ),
};

const Sint32 pl18_own_16[] = {
	CG_FRAME(     3,          0,    0,    0,   289, 0x143d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1025,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  45,   66,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   292,     -1,  45,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_16_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   292,     -1,  45,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_16_loop ),
};

const Sint32 pl18_own_17[] = {
	CG_FRAME(     3,          0,    0,    0,   289, 0x143d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1025,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  45,  101,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   292,     -1,  45,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   292,     -1,  45,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_17_loop ),
};

const Sint32 pl18_own_71[] = {
	CG_FRAME(     4,          0,    0,    1,   397,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1433,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_71_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_71_loop ),
};

/* own 18: pl18_sp42 (18 + atck_level) */
const Sint32 pl18_own_18[] = {
	CG_FRAME(     6,          0,    0,    1,   397,     -1,  48,   78,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1433,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_18_loop ),
};

const Sint32 pl18_own_19[] = {
	CG_FRAME(     6,          0,    0,    1,   397,     -1,  48,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1433,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_19_loop ),
};

const Sint32 pl18_own_20[] = {
	CG_FRAME(     6,          0,    0,    1,   397,     -1,  48,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1433,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_20_loop ),
};

const Sint32 pl18_own_21[] = {
	CG_FRAME(     6,          0,    0,    1,   397,     -1,  48,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1433,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_21_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_21_loop ),
};

const Sint32 pl18_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

const Sint32 pl18_own_63_loop[] = {
	CG_FRAME(     8,          0,    0,    1,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_NEXT( pl18_own_63_loop ),
};

const Sint32 pl18_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
};

const Sint32 pl18_own_64_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_NEXT( pl18_own_64_loop ),
};

const Sint32 pl18_own_65[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_65 ),
};

const Sint32 pl18_own_66[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_66 ),
};

const Sint32 pl18_own_67[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_67 ),
};

/* own 22: pl18_sp50 */
const Sint32 pl18_own_22[] = {
	CG_FRAME(     6,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 23: pl18_sp55 */
const Sint32 pl18_own_23[] = {
#ifdef CVS2_REV2
	CG_FRAME(    16,          0,    0,    1,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    1,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    16,          0,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     7,          0,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 24: pl18_sp51 */
const Sint32 pl18_own_24[] = {
	CG_FRAME(    12,          0,    0,    1,   440,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   441,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 25: pl18_sp52 */
const Sint32 pl18_own_25[] = {
	CG_FRAME(     4,          0,    0,    1,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   443, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   443, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_68[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_68 ),
};

const Sint32 pl18_own_69[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_69 ),
};

const Sint32 pl18_own_70[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_70 ),
};

/* own 50: pl18_nage0 */
const Sint32 pl18_own_50[] = {
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   465, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
};

/* own 51: pl18_nage1 */
const Sint32 pl18_own_51[] = {
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_51_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_51_loop ),
};

/* own 28: pl18_sp61 */
const Sint32 pl18_own_28[] = {
	CG_FRAME(     8,          0,    0,    1,   403, 0x301f,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
};

const Sint32 pl18_own_28_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_NEXT( pl18_own_28_loop ),
};

/* own 29: pl18_sp63, pl18_spa5 */
const Sint32 pl18_own_29[] = {
	CG_FRAME(    12,          0,    0,    0,   414,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   415,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416, 0x1025,   3,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   418, 0x3020,   3,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   418,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   419,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* own 30: pl18_sp70 (30 + atck_level) */
const Sint32 pl18_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   421,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   421, 0x301d,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   422, 0x1022,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   423,     -1,  47,   27,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   424,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   421,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   421, 0x301d,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   422, 0x1022,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   423,     -1,  47,  102,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   424,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_32[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   421, 0x301d,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   421,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   422, 0x1022,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   423,     -1,  47,   26,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   424,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   425,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

/* own 33: pl18_sp73 */
const Sint32 pl18_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 34: pl18_sp80 (34 + atck_level) */
const Sint32 pl18_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   426,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   427,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428, 0x301e,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   428, 0x1022,  47,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   429,     -1,  47,   70,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   429,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   395,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 37: pl18_sp90 */
const Sint32 pl18_own_37[] = {
	CG_FRAME(     8,          0,    0,    1,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    1,    1,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

/* own 38: pl18_sp93 */
const Sint32 pl18_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   435, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   435, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_38_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_38_loop ),
};

/* own 6: pl18_sp20 */
const Sint32 pl18_own_06[] = {
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_06_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_06_loop ),
};

/* own 41: pl18_spa3 (41 + atck_level) */
const Sint32 pl18_own_41[] = {
	CG_FRAME(    10,          0,    0,    1,   403, 0x301f,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
};

const Sint32 pl18_own_42[] = {
	CG_FRAME(    10,          0,    0,    1,   403, 0x301f,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
};

const Sint32 pl18_own_43[] = {
	CG_FRAME(    10,          0,    0,    1,   403, 0x301f,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   408, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
};

/* own 44: pl18_spa7 */
const Sint32 pl18_own_44[] = {
	CG_FRAME(     1,          0,    0,    1,   440, 0x301c,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    39,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
};

/* own 45: pl18_spa8 */
const Sint32 pl18_own_45[] = {
	CG_FRAME(     1,          0,    0,    1,   443, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   443, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   135,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   136,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl18_nml_72[] = {
	CG_FRAME(     2,          3,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1224,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  62,  110,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   347,     -1,  62,  110,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl18_shot_tbl[] = {
	pl18_shot_00, pl18_shot_01, pl18_shot_02, pl18_shot_03, pl18_shot_03, pl18_shot_03,
	0,
};

const Sint32 pl18_shot_00[] = {
	CG_FRAME(     1,          0,    0,    1,     0,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     2,     -1,   0,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     3,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_00_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_00_loop ),
};

const Sint32 pl18_shot_01[] = {
	CG_FRAME(     2,          0,    0,    1,     0,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     2,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     3,     -1,   0,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     4,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     5,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     6,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     7,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     8,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   0,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_01_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_01_loop ),
};

const Sint32 pl18_shot_02[] = {
	CG_FRAME(     3,          0,    0,    1,     0,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     2,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     3,     -1,   0,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     4,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     5,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     6,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     7,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     8,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     9,     -1,   0,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_02_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_02_loop ),
};

const Sint32 pl18_shot_03[] = {
	CG_FRAME(     1,          0,    0,    1,    60,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    61,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    62,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    63,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    64,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    65,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    66,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    67,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    68,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    69,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    70,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    71,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    72,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    73,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    74,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    75,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    76,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    77,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    78,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    79,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    80,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    81,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    82,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    83,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    85,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    86,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    87,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    88,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    89,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl18_ef_tbl[] = {
	pl18_ef_00, pl18_ef_00, pl18_ef_02, pl18_ef_03, pl18_ef_04, pl18_ef_05,
	pl18_ef_06, pl18_ef_07, pl18_ef_08, pl18_ef_09, 0,
};

const Sint32 pl18_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   446,     -1 ),
};

const Sint32 pl18_ef_02[] = {
	CG_EF_FRAME(     5,          0,    0,    1,   447,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    1,   448,     -1 ),
};

const Sint32 pl18_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   448,     -1 ),
};

const Sint32 pl18_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   457,     -1 ),
};

const Sint32 pl18_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   231,     -1 ),
};

const Sint32 pl18_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   232,     -1 ),
};

const Sint32 pl18_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   233,     -1 ),
};

const Sint32 pl18_ef_08[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   234,     -1 ),
};

const Sint32 pl18_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   235,     -1 ),
};

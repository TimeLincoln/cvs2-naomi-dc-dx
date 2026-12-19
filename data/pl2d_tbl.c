/* Shin Gouki (a boss) (fighter 45): the animations, PL2D_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl2d_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl2d_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl2d.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl2d_GROUP_tbl     a group's animations
   pl2d_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl2d_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl2d_shot_NN, pl2d_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl2d_unused_NN     frames that nothing reaches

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

extern const Sint32 pl2d_nml_50[], pl2d_nml_00[], pl2d_nml_01[], pl2d_nml_04[], pl2d_nml_05[], pl2d_nml_06[],
	pl2d_nml_06_loop[], pl2d_nml_07[], pl2d_nml_08[], pl2d_nml_09[], pl2d_nml_09_loop[], pl2d_nml_10[],
	pl2d_nml_11[], pl2d_nml_12[], pl2d_nml_12_loop[], pl2d_nml_13[], pl2d_nml_14[], pl2d_nml_15[],
	pl2d_nml_15_loop[], pl2d_nml_02[], pl2d_nml_03[], pl2d_nml_16[], pl2d_nml_16_loop[], pl2d_nml_17[],
	pl2d_nml_17_loop[], pl2d_nml_18[], pl2d_nml_51[], pl2d_nml_19[], pl2d_nml_19_loop[], pl2d_nml_20[],
	pl2d_nml_20_loop[], pl2d_nml_37[], pl2d_nml_38[], pl2d_nml_21[], pl2d_nml_22[], pl2d_nml_23[],
	pl2d_nml_23_loop[], pl2d_nml_24[], pl2d_nml_25[], pl2d_nml_26[], pl2d_nml_26_loop[], pl2d_nml_27[],
	pl2d_nml_28[], pl2d_nml_29[], pl2d_nml_29_loop[], pl2d_nml_64[], pl2d_nml_65[], pl2d_nml_66[],
	pl2d_nml_69[], pl2d_nml_70[], pl2d_nml_67[], pl2d_nml_68[], pl2d_nml_30[], pl2d_nml_30_loop[],
	pl2d_nml_62[], pl2d_nml_62_loop[], pl2d_nml_32[], pl2d_nml_34[], pl2d_nml_54[], pl2d_nml_55[],
	pl2d_nml_56[], pl2d_nml_33[], pl2d_nml_35[], pl2d_nml_82[], pl2d_nml_36[], pl2d_nml_83[], pl2d_nml_81[],
	pl2d_nml_39[], pl2d_nml_39_loop[], pl2d_nml_40[], pl2d_nml_44[], pl2d_nml_45[], pl2d_nml_42[],
	pl2d_dm_00[], pl2d_dm_01[], pl2d_dm_01_loop[], pl2d_dm_02[], pl2d_dm_02_loop[], pl2d_dm_03[],
	pl2d_dm_03_loop[], pl2d_dm_04[], pl2d_dm_04_loop[], pl2d_dm_05[], pl2d_dm_05_loop[], pl2d_dm_06[],
	pl2d_dm_06_loop[], pl2d_dm_07[], pl2d_dm_07_loop[], pl2d_dm_08[], pl2d_dm_08_loop[], pl2d_dm_09[],
	pl2d_dm_09_loop[], pl2d_dm_34[], pl2d_dm_19[], pl2d_dm_19_loop[], pl2d_dm_20[], pl2d_dm_20_loop[],
	pl2d_dm_21[], pl2d_dm_22[], pl2d_dm_27[], pl2d_dm_32[], pl2d_dm_32_loop[], pl2d_dm_33[], pl2d_dm_33_loop[],
	pl2d_nml_61[], pl2d_nml_52[], pl2d_dm_44[], pl2d_dm_35[], pl2d_dm_45[], pl2d_dm_23[], pl2d_dm_46[],
	pl2d_dm_36[], pl2d_dm_37[], pl2d_dm_39[], pl2d_dm_41[], pl2d_dm_42[], pl2d_dm_24[], pl2d_dm_24_loop[],
	pl2d_dm_26[], pl2d_dm_25[], pl2d_dm_25_loop[], pl2d_dm_47[], pl2d_dm_47_loop[], pl2d_dm_48[],
	pl2d_dm_48_loop[], pl2d_own_45[], pl2d_own_45_loop[], pl2d_own_46[], pl2d_own_46_loop[], pl2d_own_52[],
	pl2d_own_53[], pl2d_own_54[], pl2d_own_55[], pl2d_own_58[], pl2d_own_58_loop[], pl2d_own_56[],
	pl2d_own_57[], pl2d_own_59[], pl2d_own_41[], pl2d_own_41_loop[], pl2d_own_43[], pl2d_own_42[],
	pl2d_own_51[], pl2d_own_50[], pl2d_own_34[], pl2d_own_34_loop[], pl2d_own_49[], pl2d_own_49_loop[],
	pl2d_own_24[], pl2d_own_24_loop[], pl2d_own_25[], pl2d_own_25_loop[], pl2d_own_47[], pl2d_own_47_loop[],
	pl2d_own_06[], pl2d_own_06_loop[], pl2d_own_07[], pl2d_own_07_loop[], pl2d_own_08[], pl2d_own_08_loop[],
	pl2d_own_37[], pl2d_own_38[], pl2d_own_38_loop[], pl2d_own_39[], pl2d_own_39_loop[], pl2d_own_40[],
	pl2d_own_40_loop[], pl2d_own_18[], pl2d_own_21[], pl2d_own_21_loop[], pl2d_own_35[], pl2d_unused_00[],
	pl2d_own_09[], pl2d_own_09_loop[], pl2d_own_13[], pl2d_own_10[], pl2d_own_11[], pl2d_own_12[],
	pl2d_own_14[], pl2d_own_14_loop[], pl2d_own_15[], pl2d_own_15_loop[], pl2d_own_16[], pl2d_own_16_loop[],
	pl2d_own_17[], pl2d_own_00[], pl2d_own_00_loop[], pl2d_own_01[], pl2d_own_01_loop[], pl2d_own_02[],
	pl2d_own_02_loop[], pl2d_own_03[], pl2d_own_44[], pl2d_atck_00[], pl2d_atck_01[], pl2d_atck_02[],
	pl2d_atck_03[], pl2d_atck_04[], pl2d_atck_05[], pl2d_nml_71[], pl2d_atck_06[], pl2d_atck_08[],
	pl2d_nml_72[], pl2d_atck_09[], pl2d_atck_10[], pl2d_atck_11[], pl2d_atck_12[], pl2d_atck_13[],
	pl2d_atck_14[], pl2d_atck_15[], pl2d_atck_16[], pl2d_atck_17[], pl2d_atck_18[], pl2d_atck_18_loop[],
	pl2d_atck_19[], pl2d_atck_20[], pl2d_atck_21[], pl2d_atck_27[], pl2d_atck_22[], pl2d_atck_28[],
	pl2d_atck_23[], pl2d_atck_29[], pl2d_atck_30[], pl2d_atck_31[], pl2d_atck_31_loop[], pl2d_own_28[],
	pl2d_own_28_loop[], pl2d_own_29[], pl2d_own_29_loop[], pl2d_own_30[], pl2d_own_30_loop[], pl2d_own_31[],
	pl2d_shot_00[], pl2d_shot_00_loop[], pl2d_shot_01[], pl2d_shot_01_loop[], pl2d_shot_02[],
	pl2d_shot_02_loop[], pl2d_shot_03[], pl2d_shot_06[], pl2d_shot_06_loop[], pl2d_shot_09[],
	pl2d_shot_09_loop[], pl2d_shot_12[], pl2d_shot_12_loop[], pl2d_shot_15[], pl2d_shot_16[], pl2d_shot_17[],
	pl2d_shot_18[], pl2d_shot_19[], pl2d_ef_00[], pl2d_ef_01[], pl2d_ef_02[], pl2d_ef_03[], pl2d_ef_04[],
	pl2d_ef_05[], pl2d_ef_06[], pl2d_ef_07[], pl2d_ef_08[], pl2d_atck_32[];
extern const Sint32 *const pl2d_unk_04[], *const pl2d_nml_tbl[], *const pl2d_own_tbl[], *const pl2d_atck_tbl[],
	*const pl2d_dm_tbl[], *const pl2d_shot_tbl[], *const pl2d_ef_tbl[];
extern const Sint32 *const *const pl2d_grp_tbl[];
extern const void *const pl2d_char_head[];

const void *const pl2d_char_head[] = {
	pl2d_grp_tbl, pl2d_unk_04, pl2d_shot_tbl, pl2d_ef_tbl,
};

const Sint32 *const pl2d_unk_04[] = {
	pl2d_own_45, pl2d_own_46, pl2d_own_41, pl2d_own_51, pl2d_own_50, 0,
};

const Sint32 *const *const pl2d_grp_tbl[] = {
	pl2d_nml_tbl, pl2d_dm_tbl, pl2d_own_tbl, pl2d_atck_tbl, pl2d_nml_tbl, pl2d_dm_tbl,
	pl2d_own_tbl, pl2d_atck_tbl, pl2d_nml_tbl, pl2d_dm_tbl, pl2d_own_tbl, pl2d_atck_tbl,
};

const Sint32 *const pl2d_nml_tbl[] = {
	pl2d_nml_00, pl2d_nml_01, pl2d_nml_02, pl2d_nml_03, pl2d_nml_04, pl2d_nml_05,
	pl2d_nml_06, pl2d_nml_07, pl2d_nml_08, pl2d_nml_09, pl2d_nml_10, pl2d_nml_11,
	pl2d_nml_12, pl2d_nml_13, pl2d_nml_14, pl2d_nml_15, pl2d_nml_16, pl2d_nml_17,
	pl2d_nml_18, pl2d_nml_19, pl2d_nml_20, pl2d_nml_21, pl2d_nml_22, pl2d_nml_23,
	pl2d_nml_24, pl2d_nml_25, pl2d_nml_26, pl2d_nml_27, pl2d_nml_28, pl2d_nml_29,
	pl2d_nml_30, pl2d_nml_30, pl2d_nml_32, pl2d_nml_33, pl2d_nml_34, pl2d_nml_35,
	pl2d_nml_36, pl2d_nml_37, pl2d_nml_38, pl2d_nml_39, pl2d_nml_40, pl2d_nml_02,
	pl2d_nml_42, pl2d_nml_42, pl2d_nml_44, pl2d_nml_45, pl2d_nml_45, pl2d_nml_45,
	pl2d_nml_45, pl2d_nml_45, pl2d_nml_50, pl2d_nml_51, pl2d_nml_52, pl2d_nml_52,
	pl2d_nml_54, pl2d_nml_55, pl2d_nml_56, pl2d_nml_56, pl2d_nml_50, pl2d_nml_50,
	pl2d_nml_00, pl2d_nml_61, pl2d_nml_62, pl2d_nml_00, pl2d_nml_64, pl2d_nml_65,
	pl2d_nml_66, pl2d_nml_67, pl2d_nml_68, pl2d_nml_69, pl2d_nml_70, pl2d_nml_71,
	pl2d_nml_72, pl2d_nml_00, pl2d_nml_00, pl2d_nml_00, pl2d_nml_00, pl2d_nml_00,
	pl2d_nml_00, pl2d_nml_00, pl2d_nml_36, pl2d_nml_81, pl2d_nml_82, pl2d_nml_83,
	0,
};

const Sint32 *const pl2d_own_tbl[] = {
	pl2d_own_00, pl2d_own_01, pl2d_own_02, pl2d_own_03, pl2d_own_03, pl2d_own_03,
	pl2d_own_06, pl2d_own_07, pl2d_own_08, pl2d_own_09, pl2d_own_10, pl2d_own_11,
	pl2d_own_12, pl2d_own_13, pl2d_own_14, pl2d_own_15, pl2d_own_16, pl2d_own_17,
	pl2d_own_18, pl2d_own_18, pl2d_own_18, pl2d_own_21, pl2d_own_21, pl2d_own_21,
	pl2d_own_24, pl2d_own_25, pl2d_own_25, pl2d_own_25, pl2d_own_28, pl2d_own_29,
	pl2d_own_30, pl2d_own_31, pl2d_own_31, pl2d_own_31, pl2d_own_34, pl2d_own_35,
	pl2d_own_21, pl2d_own_37, pl2d_own_38, pl2d_own_39, pl2d_own_40, pl2d_own_41,
	pl2d_own_42, pl2d_own_43, pl2d_own_44, pl2d_own_45, pl2d_own_46, pl2d_own_47,
	pl2d_own_03, pl2d_own_49, pl2d_own_50, pl2d_own_51, pl2d_own_52, pl2d_own_53,
	pl2d_own_54, pl2d_own_55, pl2d_own_56, pl2d_own_57, pl2d_own_58, pl2d_own_59,
	0,
};

const Sint32 *const pl2d_atck_tbl[] = {
	pl2d_atck_00, pl2d_atck_01, pl2d_atck_02, pl2d_atck_03, pl2d_atck_04, pl2d_atck_05,
	pl2d_atck_06, pl2d_atck_06, pl2d_atck_08, pl2d_atck_09, pl2d_atck_10, pl2d_atck_11,
	pl2d_atck_12, pl2d_atck_13, pl2d_atck_14, pl2d_atck_15, pl2d_atck_16, pl2d_atck_17,
	pl2d_atck_18, pl2d_atck_19, pl2d_atck_20, pl2d_atck_21, pl2d_atck_22, pl2d_atck_23,
	pl2d_atck_18, pl2d_atck_19, pl2d_atck_20, pl2d_atck_27, pl2d_atck_28, pl2d_atck_29,
#ifdef CVS2_REV2
	pl2d_atck_30, pl2d_atck_31, pl2d_atck_32, 0,
#else
	pl2d_atck_30, pl2d_atck_31, 0,
#endif
};

const Sint32 *const pl2d_dm_tbl[] = {
	pl2d_dm_00, pl2d_dm_01, pl2d_dm_02, pl2d_dm_03, pl2d_dm_04, pl2d_dm_05,
	pl2d_dm_06, pl2d_dm_07, pl2d_dm_08, pl2d_dm_09, pl2d_nml_21, pl2d_nml_22,
	pl2d_nml_23, pl2d_nml_24, pl2d_nml_25, pl2d_nml_26, pl2d_nml_27, pl2d_nml_28,
	pl2d_nml_29, pl2d_dm_19, pl2d_dm_20, pl2d_dm_21, pl2d_dm_22, pl2d_dm_23,
	pl2d_dm_24, pl2d_dm_25, pl2d_dm_26, pl2d_dm_27, pl2d_dm_19, pl2d_dm_21,
	pl2d_nml_30, pl2d_nml_30, pl2d_dm_32, pl2d_dm_33, pl2d_dm_34, pl2d_dm_35,
	pl2d_dm_36, pl2d_dm_37, pl2d_dm_37, pl2d_dm_39, pl2d_dm_39, pl2d_dm_41,
	pl2d_dm_42, pl2d_nml_52, pl2d_dm_44, pl2d_dm_45, pl2d_dm_46, pl2d_dm_47,
	pl2d_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl2d_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 0: pl2d_win0, pl2d_appear1, pl2d_sp0b3_ng, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl2d_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl2d_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   226,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl2d_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   226,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl2d_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   260,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl2d_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl2d_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   268,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl2d_nml_02[] = {
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl2d_nml_03[] = {
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl2d_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_16_loop ),
};

/* nml 17: pl2d_sp023, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl2d_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl2d_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,   243,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   245,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   249,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl2d_sp032, pl2d_sp042, pl2d_sp093, pl_to_ochi */
const Sint32 pl2d_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl2d_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   254,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   259,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl2d_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   254,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl2d_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   286,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   288,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   289,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   291,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl2d_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,   283,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2d_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl2d_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2d_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2d_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   279,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl2d_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   280,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2d_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   280,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   279,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   279,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl2d_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   481,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   482,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl2d_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   482,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   481,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_29_loop ),
};

const Sint32 pl2d_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   477,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   478,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   477,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   479,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   480,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   479,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl2d_nml_69[] = {
	CG_FRAME(     1,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   325, 0x1435,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl2d_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl2d_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   320,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   321,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   322,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   324,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   325, 0x1435,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   326,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl2d_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   587,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   587,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   587,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set; dm 31: pl_dm51 */
const Sint32 pl2d_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   260,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_30_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl2d_nml_62[] = {
	CG_FRAME(     4,          0,  -32,    1,   305,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   260,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl2d_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   283,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl2d_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl2d_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl2d_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl2d_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl2d_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl2d_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 82: pl2d_appear0 (82 + pl_id) */
const Sint32 pl2d_nml_82[] = {
	CG_FRAME(     1,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   357, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    77,          0,    1,    0,   337, 0x303a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1435,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 80: pl2d_appear0 (80 + pl_id) */
const Sint32 pl2d_nml_36[] = {
	CG_FRAME(     1,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   337, 0x3039,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    78,          0,    1,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

const Sint32 pl2d_nml_83[] = {
	CG_FRAME(     1,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   362, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    77,          0,    1,    0,   347, 0x303a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1435,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

const Sint32 pl2d_nml_81[] = {
	CG_FRAME(     1,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   347, 0x3039,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    78,          0,    1,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl2d_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1435,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   325,     -1,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl2d_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_nml_00 ),
};

/* nml 44: pl2d_win2 (44 + chr_dir) */
const Sint32 pl2d_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   353,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   352,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   347,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   343,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   342,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   337,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl2d_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   753,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   778,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   781,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   761,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   762,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   763,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   764,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   765,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   759,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   760,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   760,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   758,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   758,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   758,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_00 ),
};

const Sint32 pl2d_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   745,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2d_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   745,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_01_loop ),
};

const Sint32 pl2d_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   746,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   747,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2d_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   745,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl2d_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   747,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   748,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   747,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   746,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2d_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   745,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_03_loop ),
};

const Sint32 pl2d_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   749,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2d_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   749,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2d_dm_04_loop ),
};

const Sint32 pl2d_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   750,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   751,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2d_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   749,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2d_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl2d_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   751,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   752,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   751,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   750,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2d_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   749,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2d_dm_06_loop ),
};

const Sint32 pl2d_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   754,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2d_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   754,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2d_dm_07_loop ),
};

const Sint32 pl2d_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   755,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   756,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2d_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   754,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2d_dm_08_loop ),
};

const Sint32 pl2d_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   756,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   757,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   756,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   755,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2d_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   754,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2d_dm_09_loop ),
};

const Sint32 pl2d_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   751,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl2d_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   762,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl2d_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl2d_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl2d_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl2d_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2d_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl2d_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl2d_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   771,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl2d_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   771,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2d_dm_27 ),
};

const Sint32 pl2d_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   753,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   753,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_32_loop ),
};

const Sint32 pl2d_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   751,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   778,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   780,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   781,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   778,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   780,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   781,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl2d_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   764,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl2d_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl2d_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   483,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   485,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl2d_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   278,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   280,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl2d_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   316,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   317,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   318,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   319,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl2d_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   482,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   787,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   788,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   759,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   764,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   758,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   769,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   770,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl2d_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   761,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl2d_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   762,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl2d_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl2d_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   764,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl2d_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   765,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl2d_dm_42 ),
};

const Sint32 pl2d_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   762,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   251,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl2d_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   772,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   773,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   774,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   775,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   776,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   777,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl2d_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   270,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   276,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl2d_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   745,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   782,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   783, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   784,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   785,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   786,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   276,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl2d_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   745,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   782,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   783, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   784,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   785,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   786,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_dm_48_loop ),
};

/* own 45: pl2d_nage0 */
const Sint32 pl2d_own_45[] = {
	CG_FRAME(    15,          0,    0,    0,   723,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   724, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   725,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   726,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   728,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   729,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   730,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
};

const Sint32 pl2d_own_45_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_45_loop ),
};

/* own 46: pl2d_nage0 */
const Sint32 pl2d_own_46[] = {
	CG_FRAME(    15,          0,    0,    0,   723,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   732, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   734, 0x1433,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   735,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   736,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   736,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   737,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
};

const Sint32 pl2d_own_46_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_46_loop ),
};

/* own 52: pl2d_sp0e0 */
const Sint32 pl2d_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   475, 0x3008,   1,    0,   3,     0,   0,    17,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,    17,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl2d_sp0e0 */
const Sint32 pl2d_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   477, 0x3008,   2,    0,   3,     0,   0,    18,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   478,     -1,   2,    0,   3,     0,   0,    18,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   477,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 54: pl2d_sp0e2 */
const Sint32 pl2d_own_54[] = {
	CG_FRAME(     1,          0,    0,    1,   383, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   383, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   384, 0x3010,  86,  124,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 55: pl2d_sp0e3 */
const Sint32 pl2d_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   385, 0x1434,  87,  125,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,  87,  125,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   387,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   389,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   390,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   400,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   401,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 58: pl2d_sp120 */
const Sint32 pl2d_own_58[] = {
	CG_FRAME(     3,          0,    1,    2,   325, 0xf001,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_58_loop[] = {
	CG_FRAME(     2,          0,    0,    4,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -4,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_58_loop ),
};

/* own 56: pl2d_sp122 */
const Sint32 pl2d_own_56[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x301c,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   384, 0x302b,   3,  126,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 57: pl2d_sp124 */
const Sint32 pl2d_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   385, 0x1435,  87,  127,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   387,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   389,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   390,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   392,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   394,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   397,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   399,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   400,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   401,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl2d_sp126 */
const Sint32 pl2d_own_59[] = {
	CG_FRAME(     8,          0,    0,    0,   400,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   401,     -1,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl2d_sp0b0 */
const Sint32 pl2d_own_41[] = {
	CG_FRAME(     3,          0,    0,    0,   252, 0x3010,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   252,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_41_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   252,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_41_loop ),
};

const Sint32 pl2d_own_43[] = {
	CG_FRAME(     1,          0,    0,    0,   723, 0x3019,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    82,          0,    0,    1,   343,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   346,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 42: pl2d_sp0b3_ok */
const Sint32 pl2d_own_42[] = {
	CG_FRAME(     1,          0,    0,    0,   723, 0x3019,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    82,          0,    0,    1,   353,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   356,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_51[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    1,   337,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 50: pl2d_sp0b5 (50 + pl_chr_dir) */
const Sint32 pl2d_own_50[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    1,   347,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 34: pl2d_sp080 */
const Sint32 pl2d_own_34[] = {
	CG_FRAME(     3,          0,    0,    2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -4,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   325,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   9,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_34_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   252, 0x3029,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_34_loop ),
};

const Sint32 pl2d_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x1022,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   678,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   680,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   681,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   682,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   683,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   684,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_49_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_49_loop ),
};

/* own 24: pl2d_sp050 */
const Sint32 pl2d_own_24[] = {
	CG_FRAME(     3,          0,    0,    0,   325, 0x3018,   9,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_24_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   325,     -1,   9,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   326,     -1,   9,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_24_loop ),
};

/* own 25: pl2d_sp052 (25 + atck_level) */
const Sint32 pl2d_own_25[] = {
	CG_FRAME(     1,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   677, 0x301b,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678, 0x1050,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_25_loop ),
};

/* own 47: pl2d_sp060 */
const Sint32 pl2d_own_47[] = {
	CG_FRAME(     2,          0,    0,    1,   687, 0x3009,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   688, 0x1022,  78,  121,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   689,     -1,  78,  122,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   690,     -1,  30,  123,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_47_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_47_loop ),
};

/* own 6: pl2d_sp010 (6 + atck_level) */
const Sint32 pl2d_own_06[] = {
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_06_loop ),
};

const Sint32 pl2d_own_07[] = {
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_07_loop ),
};

const Sint32 pl2d_own_08[] = {
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_08_loop ),
};

/* own 37: pl2d_sp0a0 */
const Sint32 pl2d_own_37[] = {
	CG_FRAME(     1,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   326,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   326,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   326,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   326,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   326,     -1,   1,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_37 ),
};

/* own 38: pl2d_sp0a1 (38 + atck_level) */
const Sint32 pl2d_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   678, 0x1050,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_38_loop ),
};

const Sint32 pl2d_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   678, 0x1050,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    17,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_39_loop ),
};

const Sint32 pl2d_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677, 0x300c,  36,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   678, 0x3028,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   678, 0x1050,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   681,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,  37,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_40_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_40_loop ),
};

/* own 18: pl2d_sp040 (18 + atck_level) */
const Sint32 pl2d_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   715,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   716,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   719, 0x3028,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   722,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_own_21[] = {
	CG_FRAME(     1,          0,    0,    0,   260, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   261,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_21_loop ),
};

/* own 35: pl2d_sp090 */
const Sint32 pl2d_own_35[] = {
	CG_FRAME(     2,          0,    0,   -1,   718, 0x300f,  11,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   719,     -1,  11,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   720,     -1,  11,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   715,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   716,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,  59,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   722, 0x301a,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   722, 0x3028,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   722, 0x1050,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	0x00003b50,
#else
	0x00003b4c,
#endif
};

/* own 9: pl2d_sp020 */
const Sint32 pl2d_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   698, 0x143a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   698, 0x1025,   9,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   701,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   702,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_09_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   702,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_09_loop ),
};

/* own 13: pl2d_sp022, pl2d_sp031 */
const Sint32 pl2d_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   709,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   710,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   711,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   713,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   714,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_13 ),
};

/* own 10: pl2d_sp021 (10 + atck_level) */
const Sint32 pl2d_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_10 ),
};

const Sint32 pl2d_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   97,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_11 ),
};

const Sint32 pl2d_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_12 ),
};

/* own 14: pl2d_sp030 (14 + atck_level) */
const Sint32 pl2d_own_14[] = {
	CG_FRAME(     1,          0,    0,    0,   700, 0x300a,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   701,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   702,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_14_loop ),
};

const Sint32 pl2d_own_15[] = {
	CG_FRAME(     1,          0,    0,    0,   700, 0x300a,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   701,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   702,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_15_loop ),
};

const Sint32 pl2d_own_16[] = {
	CG_FRAME(     1,          0,    0,    0,   700, 0x300a,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   701,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   702,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_16_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   703, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  34,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706, 0x1025,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  35,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   708,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_16_loop ),
};

/* own 17: pl2d_sp03_e */
const Sint32 pl2d_own_17[] = {
	CG_FRAME(     1,          0,    0,    0,   263, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_00[] = {
	CG_FRAME(     2,          0,    0,    1,   687, 0x3009,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   688, 0x1022,   9,   86,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   689,     -1,  77,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   690,     -1,  28,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_00_loop ),
};

const Sint32 pl2d_own_01[] = {
	CG_FRAME(     2,          0,    0,    1,   687, 0x3009,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   688, 0x1022,   9,   91,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   689,     -1,  77,   92,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   690,     -1,  28,   93,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_01_loop ),
};

const Sint32 pl2d_own_02[] = {
	CG_FRAME(     2,          0,    0,    1,   687, 0x3009,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   688, 0x1022,   9,   87,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   689,     -1,  78,   36,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   690,     -1,  30,   37,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_02_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_02_loop ),
};

/* own 3: pl2d_sp003 (3 + atck_level); own 48: pl2d_sp063 */
const Sint32 pl2d_own_03[] = {
	CG_FRAME(     2,          0,    0,    1,   696, 0x1440,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   697,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   697,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 44: pl2d_sp0c0 */
const Sint32 pl2d_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1435,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   486, 0x1120,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   487,     -1,  39,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   488,     -1,  39,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   489,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   517, 0x1120,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   518,     -1,  73,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   519,     -1,  73,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   520,     -1,  73,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   640,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   641,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   642, 0x1221,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  39,   65,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  39,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,  39,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   646,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   647,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   648,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   648,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   659,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660, 0x1221,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   661,     -1,  83,   99,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   662,     -1,  83,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   663,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   664,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_04[] = {
	CG_FRAME(     1,          0,    0,    0,   491,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x1322,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,  39,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,  39,   25,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  39,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  39,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   497,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   498,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523, 0x1322,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  69,   84,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  69,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  69,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  69,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     9,          0,    0,    0,   529,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   530,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 32: pl2d_nml_p03 */
const Sint32 pl2d_atck_32[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523, 0x1322,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  69,  130,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  69,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  69,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  69,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     9,          0,    0,    0,   529,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   530,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl2d_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523, 0x1322,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  69,  128,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  69,  128,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  69,  128,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  69,  128,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   529,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   530,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   501,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502, 0x1123,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  74,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,  74,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   505,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_08[] = {
	CG_FRAME(     1,          0,    0,    0,   649,     -1,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   650, 0x1224,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   651,     -1,  85,   98,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   652,     -1,  85,   98,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   653,     -1,  85,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   654,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   656,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl2d_nml_72[] = {
	CG_FRAME(     1,          0,    0,    0,   649,     -1,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   650, 0x1224,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   651,     -1,  85,  129,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   652,     -1,  85,  129,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   653,     -1,  85,  129,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   654,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   656,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534, 0x1224,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  43,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   536,     -1,  43,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   537,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   508,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509, 0x1325,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   510,     -1,  45,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,  45,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,  46,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   516,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   540,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541, 0x1325,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  49,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  50,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  50,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   545,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   546,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   550, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   551,     -1,  75,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   552,     -1,  75,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   553,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   554,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   667,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   669,     -1,  75,  100,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   670,     -1,  75,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   672,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   673,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   555,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   556, 0x1322,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  53,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,  54,   28,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559,     -1,  54,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,  54,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   561,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   562,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   550,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   554,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   566, 0x1123,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   567,     -1,  76,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   568,     -1,  76,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   569,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   570,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   570,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   630, 0x1224,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  56,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   632,     -1,  56,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  56,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   634,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   635,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   636,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   571,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   572, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   573,     -1,  64,   33,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,  64,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   575,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   577,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   578,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   579,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   581, 0x1120,  57,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   582,     -1,  57,   13,   4,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,  57,   13,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   584,     -1,  57,   13,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,  57,   13,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   584,     -1,  57,   13,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,  57,   13,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  57,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_18_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   251,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_19[] = {
	CG_FRAME(     1,          0,    0,    0,   586,     -1,  57,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   587,     -1,  57,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   588, 0x1221,  57,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589,     -1,  57,  101,   4,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,  57,  101,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,  57,  101,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   592,     -1,  57,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593,     -1,  57,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,  57,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   586,     -1,  57,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   587,     -1,  57,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   588, 0x1322,  57,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589,     -1,  57,   15,   4,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,  57,   15,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,  57,   15,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   592,     -1,  57,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593,     -1,  57,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,  57,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   594, 0x1123,  58,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  58,   14,   4,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  58,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  58,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  58,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  58,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  58,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   594,     -1,  58,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_27[] = {
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  57,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607, 0x1123,  57,   18,   4,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  57,   18,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  57,   18,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  57,   18,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  57,   18,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  57,   18,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   606,     -1,  57,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,   594, 0x1224,  58,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  58,  102,   4,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  58,  102,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  58,  102,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   594,     -1,  58,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_28[] = {
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612, 0x1224,  57,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  60,   29,   4,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   614,     -1,  60,   29,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   615,     -1,  57,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,  57,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,  57,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   600, 0x1325,  58,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601,     -1,  58,   16,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,  59,   30,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   603,     -1,  59,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,  58,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   605,     -1,  58,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_29[] = {
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   612, 0x1325,  57,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  60,   20,   4,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   614,     -1,  60,   20,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  57,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,  57,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,  57,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_18_loop ),
};

const Sint32 pl2d_atck_30[] = {
	CG_FRAME(     5,          0,    0,    0,   616,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   617,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   618,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   619, 0x1021,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   620, 0x300a,  62,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   621,     -1,  63,   32,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  63,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   623,     -1,  63,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   624,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   625,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   626,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   627,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   628,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   628,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 31: pl2d_jatck_set */
const Sint32 pl2d_atck_31[] = {
	CG_FRAME(     4,          0,    0,    1,   611, 0x3007,  70,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   612, 0x1025,  70,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  71,   85,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_atck_31_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  71,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   639,     -1,  71,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_atck_31_loop ),
};

/* own 28: pl2d_sp070 (28 + atck_level) */
const Sint32 pl2d_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,   687, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   687,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688, 0x3008,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689, 0x1022,   1,   66,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  29,   67,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   695,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   687,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   688, 0x1022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   689, 0x300d,   1,   68,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   690,     -1,  29,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_28_loop ),
};

const Sint32 pl2d_own_29[] = {
	CG_FRAME(     3,          0,    0,    0,   687, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   687,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   687, 0x3008,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688, 0x1022,   1,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,  29,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  29,   72,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   695,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   687, 0x1022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   688,     -1,   1,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   689, 0x300d,   1,   74,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   690,     -1,  29,   75,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_29_loop ),
};

const Sint32 pl2d_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   687, 0x3018,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   687,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688, 0x3008,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689, 0x1022,   1,   76,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  29,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   695,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   687,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   688, 0x1022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689, 0x3009,   1,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  29,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   695,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  29,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   687, 0x1022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   688,     -1,   1,   80,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   689, 0x300d,   1,   81,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   690,     -1,  29,   82,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_own_30_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_own_30_loop ),
};

/* own 31: pl2d_sp075 (31 + atck_level) */
const Sint32 pl2d_own_31[] = {
	CG_FRAME(     2,          0,    0,    1,   696, 0x1440,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   697,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   697,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl2d_shot_tbl[] = {
	pl2d_shot_00, pl2d_shot_01, pl2d_shot_02, pl2d_shot_03, pl2d_shot_03, pl2d_shot_03,
	pl2d_shot_06, pl2d_shot_06, pl2d_shot_06, pl2d_shot_09, pl2d_shot_09, pl2d_shot_09,
	pl2d_shot_12, pl2d_shot_12, pl2d_shot_12, pl2d_shot_15, pl2d_shot_16, pl2d_shot_17,
	pl2d_shot_18, pl2d_shot_19, 0,
};

const Sint32 pl2d_shot_00[] = {
	CG_FRAME(     2,          0,    0,    1,    83,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    84,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_00_loop ),
};

const Sint32 pl2d_shot_01[] = {
	CG_FRAME(     2,          0,    0,    1,    83,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    84,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_01_loop ),
};

const Sint32 pl2d_shot_02[] = {
	CG_FRAME(     2,          0,    0,    1,    83,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    84,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_02_loop ),
};

const Sint32 pl2d_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   142,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   143,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   144,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   145,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   147,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   149,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   150,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_03 ),
};

const Sint32 pl2d_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   110,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   111,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   113,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   114,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   110,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_06_loop ),
};

const Sint32 pl2d_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   194,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   194,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_09_loop ),
};

const Sint32 pl2d_shot_12[] = {
	CG_FRAME(     2,          0,    0,    1,   167,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   168,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   169,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   170,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_12_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   172,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   173,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   170,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2d_shot_12_loop ),
};

const Sint32 pl2d_shot_15[] = {
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    99,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   100,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   101,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   102,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   103,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   105,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   106,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   107,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   108,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_16[] = {
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   152,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   153,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   155,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   157,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   158,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   159,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   160,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   161,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   162,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   163,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   164,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   165,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   166,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_17[] = {
	CG_FRAME(     1,          0,    0,    0,   125,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   126,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   127,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   128,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   129,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   130,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   132,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   133,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   134,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   135,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   136,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   137,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   138,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   139,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   140,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_18[] = {
	CG_FRAME(     1,          0,    0,    0,   203,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   211,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   216,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   218,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2d_shot_19[] = {
	CG_FRAME(     1,          0,    0,    0,   177,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   178,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   179,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl2d_ef_tbl[] = {
	pl2d_ef_00, pl2d_ef_01, pl2d_ef_02, pl2d_ef_03, pl2d_ef_04, pl2d_ef_05,
	pl2d_ef_06, pl2d_ef_07, pl2d_ef_08, 0,
};

const Sint32 pl2d_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   476,     -1 ),
};

const Sint32 pl2d_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   478,     -1 ),
};

const Sint32 pl2d_ef_02[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   374,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   375,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   376,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   377,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   378,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   379,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   380,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   381,     -1 ),
	CG_NEXT( pl2d_ef_02 ),
};

const Sint32 pl2d_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    15,     -1 ),
	CG_NEXT( pl2d_ef_03 ),
};

const Sint32 pl2d_ef_04[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2d_ef_05[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2d_ef_06[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   325,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   326,     -1 ),
	CG_NEXT( pl2d_ef_06 ),
};

const Sint32 pl2d_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   373,     -1 ),
};

const Sint32 pl2d_ef_08[] = {
	CG_EF_FRAME(    58,          0,    0,    0,   367,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   368,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   369,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   370,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   371,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   372,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

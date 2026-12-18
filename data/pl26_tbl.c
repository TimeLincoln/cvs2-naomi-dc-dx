/* Athena (fighter 38): the animations, PL26_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl26_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl26_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl26.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl26_GROUP_tbl     a group's animations
   pl26_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl26_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl26_shot_NN, pl26_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl26_unused_NN     frames that nothing reaches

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

extern const Sint32 pl26_nml_50[], pl26_nml_00[], pl26_nml_01[], pl26_nml_04[], pl26_nml_05[], pl26_nml_06[],
	pl26_nml_06_loop[], pl26_nml_07[], pl26_nml_08[], pl26_nml_09[], pl26_nml_09_loop[], pl26_nml_10[],
	pl26_nml_11[], pl26_nml_12[], pl26_nml_12_loop[], pl26_nml_13[], pl26_nml_14[], pl26_nml_15[],
	pl26_nml_15_loop[], pl26_nml_02[], pl26_nml_03[], pl26_nml_16[], pl26_nml_16_loop[], pl26_nml_17[],
	pl26_nml_17_loop[], pl26_nml_18[], pl26_nml_51[], pl26_nml_19[], pl26_nml_19_loop[], pl26_nml_20[],
	pl26_nml_20_loop[], pl26_nml_37[], pl26_nml_38[], pl26_nml_21[], pl26_nml_22[], pl26_nml_23[],
	pl26_nml_23_loop[], pl26_nml_24[], pl26_nml_25[], pl26_nml_26[], pl26_nml_26_loop[], pl26_nml_27[],
	pl26_nml_28[], pl26_nml_29[], pl26_nml_29_loop[], pl26_nml_64[], pl26_nml_65[], pl26_nml_66[],
	pl26_nml_69[], pl26_nml_70[], pl26_nml_67[], pl26_nml_67_loop[], pl26_nml_68[], pl26_nml_30[],
	pl26_nml_30_loop[], pl26_nml_31[], pl26_nml_31_loop[], pl26_nml_62[], pl26_nml_62_loop[], pl26_nml_32[],
	pl26_nml_34[], pl26_nml_54[], pl26_nml_55[], pl26_nml_56[], pl26_nml_33[], pl26_nml_35[], pl26_nml_36[],
	pl26_nml_80[], pl26_nml_39[], pl26_nml_39_loop[], pl26_nml_40[], pl26_nml_44[], pl26_nml_45[],
	pl26_nml_46[], pl26_nml_42[], pl26_dm_00[], pl26_dm_01[], pl26_dm_01_loop[], pl26_dm_02[],
	pl26_dm_02_loop[], pl26_dm_03[], pl26_dm_03_loop[], pl26_dm_04[], pl26_dm_04_loop[], pl26_dm_05[],
	pl26_dm_05_loop[], pl26_dm_06[], pl26_dm_06_loop[], pl26_dm_07[], pl26_dm_07_loop[], pl26_dm_08[],
	pl26_dm_08_loop[], pl26_dm_09[], pl26_dm_09_loop[], pl26_dm_34[], pl26_dm_19[], pl26_dm_19_loop[],
	pl26_dm_20[], pl26_dm_20_loop[], pl26_dm_21[], pl26_dm_22[], pl26_dm_27[], pl26_dm_32[], pl26_dm_32_loop[],
	pl26_dm_33[], pl26_dm_33_loop[], pl26_nml_61[], pl26_nml_52[], pl26_dm_44[], pl26_dm_35[], pl26_dm_45[],
	pl26_dm_23[], pl26_dm_46[], pl26_dm_36[], pl26_dm_37[], pl26_dm_39[], pl26_dm_41[], pl26_dm_42[],
	pl26_dm_24[], pl26_dm_24_loop[], pl26_dm_26[], pl26_dm_25[], pl26_dm_25_loop[], pl26_dm_47[],
	pl26_dm_47_loop[], pl26_dm_48[], pl26_dm_48_loop[], pl26_own_01[], pl26_own_02[], pl26_own_03[],
	pl26_own_03_loop[], pl26_own_04[], pl26_own_06[], pl26_own_07[], pl26_own_08[], pl26_own_21[],
	pl26_own_21_loop[], pl26_own_22[], pl26_own_22_loop[], pl26_own_23[], pl26_own_23_loop[], pl26_own_24[],
	pl26_own_25[], pl26_own_26[], pl26_own_18[], pl26_own_18_loop[], pl26_own_19[], pl26_own_19_loop[],
	pl26_own_63[], pl26_own_27[], pl26_own_27_loop[], pl26_own_28[], pl26_own_30[], pl26_own_29[],
	pl26_own_31[], pl26_own_31_loop[], pl26_own_32[], pl26_own_34[], pl26_own_33[], pl26_own_35[],
	pl26_own_35_loop[], pl26_own_36[], pl26_own_38[], pl26_own_38_loop[], pl26_own_37[], pl26_own_37_loop[],
	pl26_own_39[], pl26_own_40[], pl26_own_40_loop[], pl26_own_41[], pl26_own_43[], pl26_own_43_loop[],
	pl26_own_42[], pl26_own_42_loop[], pl26_own_44[], pl26_own_09[], pl26_own_09_loop[], pl26_own_10[],
	pl26_own_10_loop[], pl26_own_11[], pl26_own_11_loop[], pl26_own_12[], pl26_own_15[], pl26_own_60[],
	pl26_own_60_loop[], pl26_own_66[], pl26_own_66_loop[], pl26_own_67[], pl26_own_67_loop[], pl26_own_68[],
	pl26_own_68_loop[], pl26_own_58[], pl26_own_59[], pl26_own_55[], pl26_own_55_loop[], pl26_own_56[],
	pl26_own_57[], pl26_own_45[], pl26_own_46[], pl26_own_46_loop[], pl26_own_52[], pl26_own_52_loop[],
	pl26_own_53[], pl26_own_53_loop[], pl26_own_54[], pl26_own_54_loop[], pl26_own_49[], pl26_own_00[],
	pl26_nml_60[], pl26_atck_00[], pl26_atck_01[], pl26_atck_02[], pl26_atck_03[], pl26_atck_04[],
	pl26_atck_05[], pl26_nml_71[], pl26_atck_06[], pl26_atck_07[], pl26_atck_08[], pl26_atck_09[],
	pl26_atck_10[], pl26_nml_72[], pl26_atck_11[], pl26_atck_12[], pl26_atck_13[], pl26_atck_14[],
	pl26_atck_15[], pl26_atck_16[], pl26_atck_17[], pl26_atck_18[], pl26_atck_19[], pl26_atck_20[],
	pl26_atck_20_loop[], pl26_atck_21[], pl26_atck_22[], pl26_atck_23[], pl26_atck_23_loop[], pl26_atck_30[],
	pl26_atck_31[], pl26_atck_32[], pl26_ef_00[], pl26_ef_02[], pl26_ef_03[], pl26_ef_04[], pl26_ef_05[],
	pl26_ef_06[], pl26_ef_07[], pl26_ef_08[], pl26_ef_09[], pl26_ef_10[], pl26_ef_11[], pl26_ef_12[],
	pl26_ef_13[], pl26_ef_14[], pl26_ef_15[], pl26_ef_16[], pl26_ef_17[], pl26_ef_18[], pl26_ef_19[],
	pl26_ef_20[], pl26_ef_21[], pl26_ef_22[], pl26_ef_23[], pl26_ef_24[], pl26_ef_25[], pl26_ef_26[],
	pl26_ef_27[], pl26_ef_28[], pl26_ef_29[], pl26_ef_30[], pl26_ef_31[], pl26_ef_32[], pl26_ef_33[],
	pl26_ef_34[], pl26_ef_35[], pl26_ef_36[], pl26_ef_37[], pl26_ef_38[], pl26_ef_39[], pl26_ef_40[],
	pl26_ef_41[], pl26_ef_42[], pl26_ef_43[], pl26_ef_44[], pl26_ef_45[], pl26_ef_46[], pl26_ef_47[],
	pl26_ef_48[], pl26_ef_49[], pl26_ef_50[], pl26_ef_51[], pl26_ef_52[], pl26_ef_53[], pl26_ef_54[],
	pl26_ef_55[], pl26_ef_56[], pl26_ef_57[], pl26_ef_58[], pl26_ef_59[], pl26_ef_60[], pl26_ef_61[],
	pl26_ef_62[], pl26_ef_63[], pl26_unused_00[], pl26_shot_00[], pl26_shot_00_loop[], pl26_shot_01[],
	pl26_shot_01_loop[], pl26_shot_02[], pl26_shot_02_loop[], pl26_shot_03[], pl26_shot_04[], pl26_shot_05[],
	pl26_shot_06[], pl26_shot_06_loop[], pl26_shot_07[], pl26_shot_07_loop[], pl26_shot_08[],
	pl26_shot_08_loop[], pl26_shot_09[], pl26_shot_10[], pl26_shot_11[], pl26_shot_12[], pl26_shot_13[],
	pl26_shot_13_loop[], pl26_shot_14[], pl26_shot_14_loop[], pl26_shot_15[], pl26_shot_15_loop[],
	pl26_unused_01[];
extern const Sint32 *const pl26_unk_04[], *const pl26_nml_tbl[], *const pl26_own_tbl[], *const pl26_atck_tbl[],
	*const pl26_dm_tbl[], *const pl26_ef_tbl[], *const pl26_shot_tbl[];
extern const Sint32 *const *const pl26_grp_tbl[];
extern const void *const pl26_char_head[];

const void *const pl26_char_head[] = {
	pl26_grp_tbl, pl26_unk_04, pl26_shot_tbl, pl26_ef_tbl,
};

const Sint32 *const pl26_unk_04[] = {
	pl26_own_01, pl26_own_02, pl26_own_03, 0,
};

const Sint32 *const *const pl26_grp_tbl[] = {
	pl26_nml_tbl, pl26_dm_tbl, pl26_own_tbl, pl26_atck_tbl, pl26_nml_tbl, pl26_dm_tbl,
	pl26_own_tbl, pl26_atck_tbl, pl26_nml_tbl, pl26_dm_tbl, pl26_own_tbl, pl26_atck_tbl,
};

const Sint32 *const pl26_nml_tbl[] = {
	pl26_nml_00, pl26_nml_01, pl26_nml_02, pl26_nml_03, pl26_nml_04, pl26_nml_05,
	pl26_nml_06, pl26_nml_07, pl26_nml_08, pl26_nml_09, pl26_nml_10, pl26_nml_11,
	pl26_nml_12, pl26_nml_13, pl26_nml_14, pl26_nml_15, pl26_nml_16, pl26_nml_17,
	pl26_nml_18, pl26_nml_19, pl26_nml_20, pl26_nml_21, pl26_nml_22, pl26_nml_23,
	pl26_nml_24, pl26_nml_25, pl26_nml_26, pl26_nml_27, pl26_nml_28, pl26_nml_29,
	pl26_nml_30, pl26_nml_31, pl26_nml_32, pl26_nml_33, pl26_nml_34, pl26_nml_35,
	pl26_nml_36, pl26_nml_37, pl26_nml_38, pl26_nml_39, pl26_nml_40, pl26_nml_02,
	pl26_nml_42, pl26_nml_42, pl26_nml_44, pl26_nml_45, pl26_nml_46, pl26_nml_45,
	pl26_nml_44, pl26_nml_45, pl26_nml_50, pl26_nml_51, pl26_nml_52, pl26_nml_52,
	pl26_nml_54, pl26_nml_55, pl26_nml_56, pl26_nml_56, pl26_nml_50, pl26_nml_50,
	pl26_nml_60, pl26_nml_61, pl26_nml_62, pl26_nml_00, pl26_nml_64, pl26_nml_65,
	pl26_nml_66, pl26_nml_67, pl26_nml_68, pl26_nml_69, pl26_nml_70, pl26_nml_71,
	pl26_nml_72, pl26_nml_00, pl26_nml_00, pl26_nml_00, pl26_nml_00, pl26_nml_00,
	pl26_nml_00, pl26_nml_00, pl26_nml_80, pl26_nml_39, pl26_nml_39, 0,
};

const Sint32 *const pl26_own_tbl[] = {
	pl26_own_00, pl26_own_01, pl26_own_02, pl26_own_03, pl26_own_04, pl26_nml_00,
	pl26_own_06, pl26_own_07, pl26_own_08, pl26_own_09, pl26_own_10, pl26_own_11,
	pl26_own_12, pl26_own_12, pl26_own_12, pl26_own_15, pl26_own_15, pl26_own_15,
	pl26_own_18, pl26_own_19, pl26_own_19, pl26_own_21, pl26_own_22, pl26_own_23,
	pl26_own_24, pl26_own_25, pl26_own_26, pl26_own_27, pl26_own_28, pl26_own_29,
	pl26_own_30, pl26_own_31, pl26_own_32, pl26_own_33, pl26_own_34, pl26_own_35,
	pl26_own_36, pl26_own_37, pl26_own_38, pl26_own_39, pl26_own_40, pl26_own_41,
	pl26_own_42, pl26_own_43, pl26_own_44, pl26_own_45, pl26_own_46, pl26_own_46,
	pl26_own_46, pl26_own_49, pl26_own_49, pl26_own_49, pl26_own_52, pl26_own_53,
	pl26_own_54, pl26_own_55, pl26_own_56, pl26_own_57, pl26_own_58, pl26_own_59,
	pl26_own_60, pl26_own_12, pl26_own_15, pl26_own_63, pl26_own_63, pl26_own_63,
	pl26_own_66, pl26_own_67, pl26_own_68, 0,
};

const Sint32 *const pl26_atck_tbl[] = {
	pl26_atck_00, pl26_atck_01, pl26_atck_02, pl26_atck_03, pl26_atck_04, pl26_atck_05,
	pl26_atck_06, pl26_atck_07, pl26_atck_08, pl26_atck_09, pl26_atck_10, pl26_atck_11,
	pl26_atck_12, pl26_atck_13, pl26_atck_14, pl26_atck_15, pl26_atck_16, pl26_atck_17,
	pl26_atck_18, pl26_atck_19, pl26_atck_20, pl26_atck_21, pl26_atck_22, pl26_atck_23,
	pl26_atck_18, pl26_atck_19, pl26_atck_20, pl26_atck_21, pl26_atck_22, pl26_atck_23,
	pl26_atck_30, pl26_atck_31, pl26_atck_32, pl26_nml_00, 0,
};

const Sint32 *const pl26_dm_tbl[] = {
	pl26_dm_00, pl26_dm_01, pl26_dm_02, pl26_dm_03, pl26_dm_04, pl26_dm_05,
	pl26_dm_06, pl26_dm_07, pl26_dm_08, pl26_dm_09, pl26_nml_21, pl26_nml_22,
	pl26_nml_23, pl26_nml_24, pl26_nml_25, pl26_nml_26, pl26_nml_27, pl26_nml_28,
	pl26_nml_29, pl26_dm_19, pl26_dm_20, pl26_dm_21, pl26_dm_22, pl26_dm_23,
	pl26_dm_24, pl26_dm_25, pl26_dm_26, pl26_dm_27, pl26_dm_19, pl26_dm_21,
	pl26_nml_30, pl26_nml_31, pl26_dm_32, pl26_dm_33, pl26_dm_34, pl26_dm_35,
	pl26_dm_36, pl26_dm_37, pl26_dm_37, pl26_dm_39, pl26_dm_39, pl26_dm_41,
	pl26_dm_42, pl26_nml_52, pl26_dm_44, pl26_dm_45, pl26_dm_46, pl26_dm_47,
	pl26_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl26_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,       88,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 0: pl26_win0, pl26_appear2, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 63: blocking_set (63 + no) */
const Sint32 pl26_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl26_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl26_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   308,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl26_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   308,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl26_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl26_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl26_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl26_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl26_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl26_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl26_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,   272,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   274,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   275,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   279,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl26_nml_51[] = {
	CG_FRAME(     5,          0,    0,    0,   281,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   282,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl26_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,   285,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   287,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   288,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   289,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   290,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   291,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   292,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_19_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   293,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   294,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl26_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   298,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   301,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_20_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   303,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   304,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl26_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   329,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   334,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl26_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   311,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl26_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl26_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl26_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl26_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   321,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl26_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   322,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl26_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   322,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   321,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   321,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl26_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   469,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl26_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   468,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_29_loop ),
};

const Sint32 pl26_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   464,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   465,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   466,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   467,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   466,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl26_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl26_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl26_nml_67[] = {
	CG_FRAME(     1,          0,    0,    0,   343,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_67_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   346,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   347,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   348,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_67_loop ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl26_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   570,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   570,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl26_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl26_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   307,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_31_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl26_nml_62[] = {
	CG_FRAME(     2,          0,    0,    1,    -1, 0x302d,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   727,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   728,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   713,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   306,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl26_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   324,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl26_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl26_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl26_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl26_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl26_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl26_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 36: pl26_appear0 */
const Sint32 pl26_nml_36[] = {
	CG_FRAME(    16,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     4,          0,    1,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     5,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 80: pl26_appear0 */
const Sint32 pl26_nml_80[] = {
	CG_FRAME(    32,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     4,          0,    2,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl26_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl26_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_00 ),
};

const Sint32 pl26_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411, 0xf003,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412, 0x1021,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412, 0x1021,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416, 0x1021,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   424, 0x3032,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_nml_46[] = {
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl26_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   772,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   773,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   774,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   775,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   802,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   803,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   805,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   783,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   785,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   786,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   787,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   788,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   789,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   790,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   791,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   792,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   792,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   781,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   782,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   782,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_00 ),
};

const Sint32 pl26_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   767,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   768,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl26_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   767,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_01_loop ),
};

const Sint32 pl26_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   768,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   768,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl26_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   767,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl26_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   769,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   770,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   769,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   768,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl26_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   767,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_03_loop ),
};

const Sint32 pl26_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   771,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   772,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl26_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   771,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl26_dm_04_loop ),
};

const Sint32 pl26_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   772,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   773,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   772,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl26_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   771,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl26_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl26_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   773,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   774,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   773,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   772,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl26_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   771,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl26_dm_06_loop ),
};

const Sint32 pl26_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   776,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   777,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl26_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   776,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl26_dm_07_loop ),
};

const Sint32 pl26_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   777,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   778,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   777,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl26_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   776,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl26_dm_08_loop ),
};

const Sint32 pl26_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   778,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   779,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   777,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl26_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   776,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl26_dm_09_loop ),
};

const Sint32 pl26_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   773,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl26_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   784,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl26_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   786,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl26_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl26_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   789,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

const Sint32 pl26_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   790,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl26_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl26_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl26_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   792,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl26_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   315,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl26_dm_27 ),
};

const Sint32 pl26_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   775,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   775,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_32_loop ),
};

const Sint32 pl26_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   773,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   802,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   802,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
};

const Sint32 pl26_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_NEXT( pl26_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl26_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   470,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   472,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl26_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   322,     -1,   2,    0,  22,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   369,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl26_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   370,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   371,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   372,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   373,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl26_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   469,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   814,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   815,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   781,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   782,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   786,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl26_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   780,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   790,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   791,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   792,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl26_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   783,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl26_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   784,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl26_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   785,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl26_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   786,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl26_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   787,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl26_dm_42 ),
};

const Sint32 pl26_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   784,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   785,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   794,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   795,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_24_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   281,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   282,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl26_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   796,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   797,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   798,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   799,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   800,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   801,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl26_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   316,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   317,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   307,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   249,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl26_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   806,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   807,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   808,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   809,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   810,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   811,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   812,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   813,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   790, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   315,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   249,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl26_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   806,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   807,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   808,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   809,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   810,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   811,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   812,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   813,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   790, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   315,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_dm_48_loop ),
};

/* own 1: pl26_nage0 */
const Sint32 pl26_own_01[] = {
	CG_FRAME(    10,          0,    1,    0,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,   57,     0 ),
	CG_FRAME(     8,          1,    2,    0,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          1,    3,    0,   741,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          1,    4,    0,   742,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          1,    5,    0,   743, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          1,    6,    1,   744, 0x3031,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    1,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    6,    1,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
};

/* own 2: pl26_nage0 */
const Sint32 pl26_own_02[] = {
	CG_FRAME(     4,          0,    1,    0,   748, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   753,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   752, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   755, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   666, 0x3031,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   756,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     7,          0,    1,    1,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
};

/* own 3: pl26_jnage0 */
const Sint32 pl26_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761, 0x300a,   3,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   762, 0x1025,   3,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   763,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   764,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   763,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   764,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   295,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_03_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   303,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   304,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_03_loop ),
};

/* own 4: pl26_jnage2 */
const Sint32 pl26_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl26_sp00 (6 + atck_level) */
const Sint32 pl26_own_06[] = {
	CG_FRAME(     2,          0,    0,    0,   638,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   641, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    1,   643, 0x3028,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   646,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_07[] = {
	CG_FRAME(     2,          0,    0,    0,   638,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   641, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    1,   643, 0x3028,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   646,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,   638,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   641, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    1,   643, 0x3028,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   646,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,  63,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: pl26_sp30 (21 + atck_level) */
const Sint32 pl26_own_21[] = {
	CG_FRAME(     4,          0,    0,    1,   647, 0x3019,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   648,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   649, 0x3029,  65,   40,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_21_loop[] = {
	CG_FRAME(     2,          0,    1,    0,   649,     -1,  65,   40,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   650,     -1,  65,   40,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   651,     -1,  65,   48,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    1,    0,   652,     -1,  65,   48,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_21_loop ),
};

const Sint32 pl26_own_22[] = {
	CG_FRAME(     4,          0,    0,    1,   647, 0x3019,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   648,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   649, 0x3029,  65,   41,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_22_loop[] = {
	CG_FRAME(     2,          0,    1,    0,   649,     -1,  65,   41,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   650,     -1,  65,   41,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   651,     -1,  65,   49,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    1,    0,   652,     -1,  65,   49,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_22_loop ),
};

const Sint32 pl26_own_23[] = {
	CG_FRAME(     4,          0,    0,    1,   647, 0x3019,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   648,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   649, 0x3029,  65,   42,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_23_loop[] = {
	CG_FRAME(     2,          0,    1,    0,   649,     -1,  65,   42,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   650,     -1,  65,   42,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   651,     -1,  65,   50,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    1,    0,   652,     -1,  65,   50,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_23_loop ),
};

/* own 24: pl26_sp32 (24 + atck_level) */
const Sint32 pl26_own_24[] = {
	CG_FRAME(     5,          0,    0,    1,   356, 0x1441,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_25[] = {
	CG_FRAME(     6,          0,    0,    1,   356, 0x1441,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_26[] = {
	CG_FRAME(     2,          0,    0,    1,   653, 0x1441,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   654,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   655, 0x1025,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,  66,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   657,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   658,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   659,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   660,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   661,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl26_sp20 (18 + atck_level) */
const Sint32 pl26_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   663,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    3,    0,   324, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   325,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    5,    0,   665, 0x300c,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    2,   666, 0x302b,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   667,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   668,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_18_loop[] = {
	CG_FRAME(     4,          0,    6,    0,   669,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   668,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_18_loop ),
};

const Sint32 pl26_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   663,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    3,    0,   324, 0x143c,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   325,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    5,    0,   665, 0x300c,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    2,   666, 0x302b,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   667,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   668,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_19_loop[] = {
	CG_FRAME(     4,          0,    6,    0,   669,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   668,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_19_loop ),
};

/* own 63: pl26_sp24 (63 + atck_level) */
const Sint32 pl26_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   669,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl26_sp60 */
const Sint32 pl26_own_27[] = {
	CG_FRAME(     1,          0,    0,    0,   311,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   343,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x301d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x302e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_27_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_27_loop ),
};

/* own 28: pl26_sp70 */
const Sint32 pl26_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   695, 0x3006,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   696, 0x302f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   697,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,  119,   697,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_30[] = {
	CG_FRAME(     4,          0,    1,  119,   698, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   699, 0x3030,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   701,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   702,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 29: pl26_sp63 */
const Sint32 pl26_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl26_sp60 */
const Sint32 pl26_own_31[] = {
	CG_FRAME(     1,          0,    0,    0,   311,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   704,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705, 0x301d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705, 0x302e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_31_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   707,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   708,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   709,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_31_loop ),
};

/* own 32: pl26_sp70 */
const Sint32 pl26_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   712, 0x3006,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   696, 0x302f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   697,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,  119,   697,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_34[] = {
	CG_FRAME(     4,          0,    1,  119,   698, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   699, 0x3030,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   701,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   702,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl26_sp63 */
const Sint32 pl26_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   710,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 35: pl26_sp60 */
const Sint32 pl26_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   713,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   713,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714, 0x301d,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714, 0x302e,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   715, 0x1437,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_35_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   716,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   718,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_35_loop ),
};

/* own 36: pl26_sp70 */
const Sint32 pl26_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   719, 0x3006,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720, 0x302f,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    3,    1,   721,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    3,  119,   721,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_38[] = {
	CG_FRAME(     4,          0,    4,  119,   722, 0x301e,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    5,    0,   723, 0x3030,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   725,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_38_loop[] = {
	CG_FRAME(     3,          0,   -1,    0,   567,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   568,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_38_loop ),
};

/* own 37: pl26_sp63 */
const Sint32 pl26_own_37[] = {
	CG_FRAME(     4,          0,    0,    0,   727,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   713,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   279,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   280,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_37_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   281,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   282,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_37_loop ),
};

/* own 39: pl26_sp65, pl26_sp73 */
const Sint32 pl26_own_39[] = {
	CG_FRAME(     6,          0,    0,    0,   283, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 40: pl26_sp60 */
const Sint32 pl26_own_40[] = {
	CG_FRAME(     3,          0,    0,    0,   729,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   729,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   730, 0x301d,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   730, 0x302e,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731, 0x1437,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   732,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   734,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_40_loop ),
};

/* own 41: pl26_sp70 */
const Sint32 pl26_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   737, 0x3006,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720, 0x302f,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    3,    1,   721,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    3,  119,   721,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_43[] = {
	CG_FRAME(     4,          0,    4,  119,   722, 0x301e,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    5,    0,   723, 0x3030,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   725,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_43_loop[] = {
	CG_FRAME(     3,          0,   -1,    0,   567,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   568,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_43_loop ),
};

/* own 42: pl26_sp63 */
const Sint32 pl26_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   735,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   713,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   279,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   280,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_42_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   281,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   282,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_42_loop ),
};

/* own 44: pl26_sp65, pl26_sp73 */
const Sint32 pl26_own_44[] = {
	CG_FRAME(     6,          0,    0,    0,   283, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: pl26_sp10 (9 + atck_level) */
const Sint32 pl26_own_09[] = {
	CG_FRAME(     4,          0,    0,    1,   670, 0x302a,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    1,   671, 0x301a,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    1,   672,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    1,   673,     -1,  70,   58,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl26_own_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   37,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   45,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_09_loop ),
};

const Sint32 pl26_own_10[] = {
	CG_FRAME(     4,          0,    1,    1,   670, 0x302a,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    1,    1,   671, 0x301a,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    1,   672,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    1,    1,   673,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   63,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  64,   64,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl26_own_10_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   38,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   46,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_10_loop ),
};

const Sint32 pl26_own_11[] = {
	CG_FRAME(     4,          0,    1,    1,   670, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    1,    1,   671, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    1,   672,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    1,    1,   673,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  72,   65,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  72,   66,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl26_own_11_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  72,   39,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  72,   47,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_11_loop ),
};

/* own 12: pl26_sp13 (12 + atck_level); own 61: pl26_spa3 */
const Sint32 pl26_own_12[] = {
	CG_FRAME(     3,          0,    0,    0,   676,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   677,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   678,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   679,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   680,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   681,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

/* own 15: pl26_sp14 (15 + atck_level); own 62: pl26_spa4 */
const Sint32 pl26_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   283, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 60: pl26_spa0 */
const Sint32 pl26_own_60[] = {
	CG_FRAME(     1,          0,    0,    1,   670, 0x302a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    1,   671, 0x301a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    1,   672,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    1,   673,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl26_own_60_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   53,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  64,   54,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   53,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  64,   54,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   53,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   54,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_NEXT( pl26_own_60_loop ),
};

/* own 66: pl26_sp10 (66 + atck_level) */
const Sint32 pl26_own_66[] = {
	CG_FRAME(     4,          0,    0,    1,   670, 0x302a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    1,   671, 0x301a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    1,   672,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    1,   673,     -1,  64,   58,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl26_own_66_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   37,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   45,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_66_loop ),
};

const Sint32 pl26_own_67[] = {
	CG_FRAME(     4,          0,    1,    1,   670, 0x302a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    1,    1,   671, 0x301a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    1,   672,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    1,    1,   673,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   63,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  64,   64,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl26_own_67_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   38,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   46,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_67_loop ),
};

const Sint32 pl26_own_68[] = {
	CG_FRAME(     4,          0,    1,    1,   670, 0x302a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    1,    1,   671, 0x301a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    1,   672,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    1,    1,   673,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   65,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  64,   66,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl26_own_68_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  64,   39,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   675,     -1,  64,   47,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_NEXT( pl26_own_68_loop ),
};

/* own 58: pl26_sp40 */
const Sint32 pl26_own_58[] = {
	CG_FRAME(     3,          0,    0,    0,   310, 0x1021,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   738, 0x300d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   667,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   756,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl26_sp41 */
const Sint32 pl26_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   756,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   692,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   693,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   694,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   402, 0x3031,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   405,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 55: pl26_sp50 */
const Sint32 pl26_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   682, 0x301b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676, 0x302c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_55_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   687,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_55_loop ),
};

/* own 56: pl26_sp51 */
const Sint32 pl26_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,   63,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,   63,     0 ),
	CG_NEXT( pl26_own_56 ),
};

/* own 57: pl26_sp52 */
const Sint32 pl26_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   327, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 45: pl26_sp80 */
const Sint32 pl26_own_45[] = {
	CG_FRAME(     3,          0,    0,    0,   647,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   648, 0x301c,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   648,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 46: pl26_sp82 (46 + atck_level), pl26_sp84 (46 + atck_level) */
const Sint32 pl26_own_46[] = {
	CG_FRAME(     2,          0,    0,    1,   648, 0x3029,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_46_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   649,     -1,  29,   51,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   650,     -1,  29,   52,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   651,     -1,  29,   51,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   652,     -1,  29,   52,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_46_loop ),
};

/* own 52: pl26_sp84 (52 + atck_level) */
const Sint32 pl26_own_52[] = {
	CG_FRAME(     2,          0,    0,    1,   648, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_52_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   649,     -1,   1,   51,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   650,     -1,   1,   52,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   651,     -1,   1,   51,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   652,     -1,   1,   52,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_52_loop ),
};

const Sint32 pl26_own_53[] = {
	CG_FRAME(     2,          0,    0,    1,   648, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_53_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   649,     -1,   1,   59,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   650,     -1,   1,   60,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   651,     -1,   1,   59,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   652,     -1,   1,   60,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_53_loop ),
};

const Sint32 pl26_own_54[] = {
	CG_FRAME(     2,          0,    0,    1,   648, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_own_54_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   649,     -1,   1,   61,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   650,     -1,   1,   62,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   651,     -1,   1,   61,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   652,     -1,   1,   62,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_own_54_loop ),
};

/* own 49: pl26_sp84 (49 + atck_level) */
const Sint32 pl26_own_49[] = {
	CG_FRAME(     2,          0,    0,    1,   653, 0x1441,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   654,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   655, 0x1025,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,  66,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   657,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   658,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   659,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   660,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   661,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: pl26_sp90 */
const Sint32 pl26_own_00[] = {
	CG_FRAME(     4,          0,    0,    0,   311, 0x3010,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   376,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   378,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   378,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   378,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 60: pl_delta_set */
const Sint32 pl26_nml_60[] = {
	CG_FRAME(     2,          0,    0,    0,   765,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   766,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   475, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   476,     -1,  32,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   477,     -1,  32,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   478,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   499, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   500,     -1,  33,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   501,     -1,  33,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   502,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   475, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   476,     -1,  34,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   477,     -1,  34,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   478,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   602, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   603,     -1,  35,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   604,     -1,  35,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   605,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_04[] = {
	CG_FRAME(     2,          5,    0,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  36,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   483,     -1,  36,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   483,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   484,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_05[] = {
	CG_FRAME(     1,          0,    0,    0,   503,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   505,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   506,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507, 0x1322,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,  38,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  38,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl26_nml_71[] = {
	CG_FRAME(     1,          0,    0,    0,   503,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   505,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   506,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507, 0x1322,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,  38,   67,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  38,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  39,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  39,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_07[] = {
	CG_FRAME(     4,          0,    0,    0,   512,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   514,     -1,  40,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  40,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   516,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   518,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_08[] = {
	CG_FRAME(     2,          4,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   486, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  39,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1,  39,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,  41,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,  41,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   611,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_10[] = {
	CG_FRAME(     3,          4,    0,    0,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  42,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,  42,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   497,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl26_nml_72[] = {
	CG_FRAME(     3,          4,    0,    0,   492,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   494, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  42,   68,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,  42,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   497,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_11[] = {
	CG_FRAME(     1,          0,    4,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   521,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   522,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   523, 0x1325,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524,     -1,  43,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   525,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   526,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   530, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   531,     -1,  45,   13,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   532,     -1,  45,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   533,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   534,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_13[] = {
	CG_FRAME(     3,          4,    0,    0,   615,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   616, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   617,     -1,  46,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   618,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,  47,   17,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  47,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,  47,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   539,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   540,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   541, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   542,     -1,  48,   14,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   543,     -1,  48,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   544,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   620,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   621,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   622, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   623,     -1,  49,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   624,     -1,  49,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   625,     -1,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_17[] = {
	CG_FRAME(     2,          3,    0,    0,   545,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   546,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  50,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   550,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   551,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_18[] = {
	CG_FRAME(     3,          4,    0,    0,   556,     -1,  57,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   557, 0x1120,  57,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  51,   19,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   557,     -1,  57,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   556,     -1,  57,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

const Sint32 pl26_atck_19[] = {
	CG_FRAME(     2,          1,    0,    0,   627,     -1,  57,    0,   0,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,  57,    0,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   629, 0x1221,  57,    0,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   630,     -1,  52,   21,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631,     -1,  52,   21,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   632,     -1,  52,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   633,     -1,  57,    0,   3,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   634,     -1,  57,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  57,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   281,     -1,  57,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

const Sint32 pl26_atck_20[] = {
	CG_FRAME(     4,          3,    0,    0,   560,     -1,  57,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   561,     -1,  57,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   562, 0x1322,  57,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563,     -1,  53,   23,   4,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,  53,   23,   4,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   565,     -1,  53,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   566,     -1,  57,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_20_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   567,     -1,  57,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   568,     -1,  57,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_atck_20_loop ),
};

const Sint32 pl26_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   569,     -1,  57,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570, 0x1123,  57,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,  54,   20,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,  54,   20,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,  54,   20,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,  54,   20,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,  54,   20,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,  57,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   569,     -1,  57,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

const Sint32 pl26_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  57,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576, 0x1224,  57,    0,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635,     -1,  55,   22,   4,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   636,     -1,  55,   22,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   637,     -1,  55,    0,   3,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,  57,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  57,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   280,     -1,  57,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

const Sint32 pl26_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  57,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  57,    0,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576, 0x1325,  57,    0,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   577,     -1,  56,   24,   4,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,  56,   24,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,  56,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   580,     -1,  57,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  57,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_23_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   567,     -1,  57,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   568,     -1,  57,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_atck_23_loop ),
};

/* atck 30: pl26_nml_p02 */
const Sint32 pl26_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   583, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   584,     -1,  58,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   585,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   586,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   587, 0x1224,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   588,     -1,  60,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   589,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   590,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   591, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   592,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   307,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_atck_31[] = {
	CG_FRAME(     4,          0,    0,    0,   593,     -1,  62,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   594, 0x1325,  62,    0,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,  62,   34,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  62,   34,   0,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  62,   34,   0,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  62,   34,   0,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  62,   34,   0,    43,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,  62,    0,   3,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,  62,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,  62,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  62,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   280,     -1,  62,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_nml_51 ),
};

/* atck 32: pl26_jatck00 */
const Sint32 pl26_atck_32[] = {
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   304,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl26_ef_tbl[] = {
	pl26_ef_00, pl26_ef_00, pl26_ef_02, pl26_ef_03, pl26_ef_04, pl26_ef_05,
	pl26_ef_06, pl26_ef_07, pl26_ef_08, pl26_ef_09, pl26_ef_10, pl26_ef_11,
	pl26_ef_12, pl26_ef_13, pl26_ef_14, pl26_ef_15, pl26_ef_16, pl26_ef_17,
	pl26_ef_18, pl26_ef_19, pl26_ef_20, pl26_ef_21, pl26_ef_22, pl26_ef_23,
	pl26_ef_24, pl26_ef_25, pl26_ef_26, pl26_ef_27, pl26_ef_28, pl26_ef_29,
	pl26_ef_30, pl26_ef_31, pl26_ef_32, pl26_ef_33, pl26_ef_34, pl26_ef_35,
	pl26_ef_36, pl26_ef_37, pl26_ef_38, pl26_ef_39, pl26_ef_40, pl26_ef_41,
	pl26_ef_42, pl26_ef_43, pl26_ef_44, pl26_ef_45, pl26_ef_46, pl26_ef_47,
	pl26_ef_48, pl26_ef_49, pl26_ef_50, pl26_ef_51, pl26_ef_52, pl26_ef_53,
	pl26_ef_54, pl26_ef_55, pl26_ef_56, pl26_ef_57, pl26_ef_58, pl26_ef_59,
	pl26_ef_60, pl26_ef_61, pl26_ef_62, pl26_ef_63, 0,
};

const Sint32 pl26_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    85,     -1 ),
};

const Sint32 pl26_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    86,     -1 ),
};

const Sint32 pl26_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    87,     -1 ),
};

const Sint32 pl26_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    88,     -1 ),
};

const Sint32 pl26_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    95,     -1 ),
	CG_NEXT( pl26_ef_05 ),
};

const Sint32 pl26_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    90,     -1 ),
};

const Sint32 pl26_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    91,     -1 ),
};

const Sint32 pl26_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1 ),
};

const Sint32 pl26_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    93,     -1 ),
};

const Sint32 pl26_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl26_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl26_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl26_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl26_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl26_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl26_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    45,     -1 ),
};

const Sint32 pl26_ef_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    46,     -1 ),
};

const Sint32 pl26_ef_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    47,     -1 ),
};

const Sint32 pl26_ef_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl26_ef_20[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    64,     -1 ),
	CG_NEXT( pl26_ef_20 ),
};

const Sint32 pl26_ef_21[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_22[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    77,     -1 ),
	CG_NEXT( pl26_ef_22 ),
};

const Sint32 pl26_ef_23[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    84,     -1 ),
	CG_NEXT( pl26_ef_23 ),
};

const Sint32 pl26_ef_24[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   685,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   686,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   687,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   685,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   686,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   687,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   685,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   686,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   687,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,   100,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103, 0x302d ),
	CG_EF_FRAME(     1,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_25[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    28,     -1 ),
	CG_NEXT( pl26_ef_25 ),
};

const Sint32 pl26_ef_26[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   101, 0x302d ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   111,     -1 ),
	CG_NEXT( pl26_ef_26 ),
};

const Sint32 pl26_ef_27[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   171,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   172,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   173,     -1 ),
	CG_NEXT( pl26_ef_27 ),
};

const Sint32 pl26_ef_28[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   174,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   175,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   176,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   177,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   178,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   179,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1 ),
	CG_NEXT( pl26_ef_27 ),
};

const Sint32 pl26_ef_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    29,     -1 ),
};

const Sint32 pl26_ef_30[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    56,     -1 ),
	CG_NEXT( pl26_ef_30 ),
};

const Sint32 pl26_ef_31[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    52,     -1 ),
	CG_NEXT( pl26_ef_31 ),
};

const Sint32 pl26_ef_32[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_33[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl26_ef_34[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl26_ef_35[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl26_ef_36[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl26_ef_37[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl26_ef_38[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl26_ef_39[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl26_ef_40[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl26_ef_41[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl26_ef_42[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     9,     -1 ),
};

const Sint32 pl26_ef_43[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    10,     -1 ),
};

const Sint32 pl26_ef_44[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl26_ef_45[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    12,     -1 ),
};

const Sint32 pl26_ef_46[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl26_ef_47[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    14,     -1 ),
};

const Sint32 pl26_ef_48[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    15,     -1 ),
};

const Sint32 pl26_ef_49[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    16,     -1 ),
};

const Sint32 pl26_ef_50[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    17,     -1 ),
};

const Sint32 pl26_ef_51[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    18,     -1 ),
};

const Sint32 pl26_ef_52[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    19,     -1 ),
};

const Sint32 pl26_ef_53[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    20,     -1 ),
};

const Sint32 pl26_ef_54[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   212,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   213,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   214,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   215,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   216,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   217,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   218,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   219,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   220,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   221,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   222,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   223,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   224,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   225,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   226,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   227,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   228,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   229,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   230,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   231,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   232,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   233,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   234,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   235,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   236,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   237,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   238,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   239,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   240,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   241,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   242,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   243,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   244,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   245,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   246,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   247,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   248,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_55[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   148,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_56[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_57[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   196,     -1 ),
	CG_NEXT( pl26_ef_57 ),
};

const Sint32 pl26_ef_58[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   197,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   198,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   199,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   200,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   201,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   202,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   203,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   204,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   205,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   206,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   207,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   208,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   209,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   210,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   211,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_59[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   184, 0x302d ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl26_ef_60[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   407,     -1 ),
};

const Sint32 pl26_ef_61[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl26_ef_62[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   167,     -1 ),
	CG_NEXT( pl26_ef_62 ),
};

const Sint32 pl26_ef_63[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   688,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   689,     -1 ),
	CG_NEXT( pl26_ef_63 ),
};

const Sint32 pl26_unused_00[] = {	/* nothing reaches it */
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 *const pl26_shot_tbl[] = {
	pl26_shot_00, pl26_shot_01, pl26_shot_02, pl26_shot_03, pl26_shot_04, pl26_shot_05,
	pl26_shot_06, pl26_shot_07, pl26_shot_08, pl26_shot_09, pl26_shot_10, pl26_shot_11,
	pl26_shot_12, pl26_shot_13, pl26_shot_14, pl26_shot_15, 0,
};

const Sint32 pl26_shot_00[] = {
	CG_FRAME(     2,          0,    0,    1,    44,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    21,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_00_loop ),
};

const Sint32 pl26_shot_01[] = {
	CG_FRAME(     2,          0,    0,    1,    44,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    21,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_01_loop ),
};

const Sint32 pl26_shot_02[] = {
	CG_FRAME(     2,          0,    0,    1,    44,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    21,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_02_loop ),
};

const Sint32 pl26_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    64,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_03 ),
};

const Sint32 pl26_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    64,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_04 ),
};

const Sint32 pl26_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    64,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_05 ),
};

const Sint32 pl26_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_06_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_06_loop ),
};

const Sint32 pl26_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_07_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_07_loop ),
};

const Sint32 pl26_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_08_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_08_loop ),
};

const Sint32 pl26_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_09 ),
};

const Sint32 pl26_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_10 ),
};

const Sint32 pl26_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_11 ),
};

const Sint32 pl26_shot_12[] = {
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_13[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_13_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_13_loop ),
};

const Sint32 pl26_shot_14[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_14_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_14_loop ),
};

const Sint32 pl26_shot_15[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl26_shot_15_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   172,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   173,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl26_shot_15_loop ),
};

const Sint32 pl26_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

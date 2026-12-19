/* Joe Higashi (fighter 34): the animations, PL22_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl22_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl22_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl22.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl22_GROUP_tbl     a group's animations
   pl22_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl22_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl22_shot_NN, pl22_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl22_unused_NN     frames that nothing reaches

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

extern const Sint32 pl22_nml_50[], pl22_nml_00[], pl22_nml_01[], pl22_nml_04[], pl22_nml_05[], pl22_nml_06[],
	pl22_nml_06_loop[], pl22_nml_07[], pl22_nml_08[], pl22_nml_09[], pl22_nml_09_loop[], pl22_nml_10[],
	pl22_nml_11[], pl22_nml_12[], pl22_nml_12_loop[], pl22_nml_13[], pl22_nml_14[], pl22_nml_15[],
	pl22_nml_15_loop[], pl22_nml_02[], pl22_nml_03[], pl22_nml_16[], pl22_nml_16_loop[], pl22_nml_17[],
	pl22_nml_17_loop[], pl22_nml_18[], pl22_nml_51[], pl22_nml_19[], pl22_nml_19_loop[], pl22_nml_20[],
	pl22_nml_20_loop[], pl22_nml_37[], pl22_nml_38[], pl22_nml_21[], pl22_nml_22[], pl22_nml_23[],
	pl22_nml_23_loop[], pl22_nml_24[], pl22_nml_25[], pl22_nml_26[], pl22_nml_26_loop[], pl22_nml_27[],
	pl22_nml_28[], pl22_nml_29[], pl22_nml_29_loop[], pl22_nml_64[], pl22_nml_65[], pl22_nml_66[],
	pl22_nml_69[], pl22_nml_70[], pl22_nml_67[], pl22_nml_68[], pl22_nml_30[], pl22_nml_30_loop[],
	pl22_nml_31[], pl22_nml_31_loop[], pl22_nml_62[], pl22_nml_62_loop[], pl22_nml_32[], pl22_nml_34[],
	pl22_nml_54[], pl22_nml_55[], pl22_nml_56[], pl22_nml_33[], pl22_nml_35[], pl22_nml_36[], pl22_nml_80[],
	pl22_nml_81[], pl22_nml_81_loop[], pl22_nml_82[], pl22_nml_39[], pl22_nml_39_loop[], pl22_nml_40[],
	pl22_nml_44[], pl22_nml_45[], pl22_nml_45_loop[], pl22_nml_42[], pl22_dm_00[], pl22_dm_01[],
	pl22_dm_01_loop[], pl22_dm_02[], pl22_dm_02_loop[], pl22_dm_03[], pl22_dm_03_loop[], pl22_dm_04[],
	pl22_dm_04_loop[], pl22_dm_05[], pl22_dm_05_loop[], pl22_dm_06[], pl22_dm_06_loop[], pl22_dm_07[],
	pl22_dm_07_loop[], pl22_dm_08[], pl22_dm_08_loop[], pl22_dm_09[], pl22_dm_09_loop[], pl22_dm_34[],
	pl22_dm_19[], pl22_dm_19_loop[], pl22_dm_20[], pl22_dm_20_loop[], pl22_dm_21[], pl22_dm_22[], pl22_dm_27[],
	pl22_dm_32[], pl22_dm_32_loop[], pl22_dm_33[], pl22_dm_33_loop[], pl22_nml_61[], pl22_nml_52[],
	pl22_dm_44[], pl22_dm_35[], pl22_dm_45[], pl22_dm_23[], pl22_dm_46[], pl22_dm_36[], pl22_dm_37[],
	pl22_dm_39[], pl22_dm_41[], pl22_dm_42[], pl22_dm_24[], pl22_dm_24_loop[], pl22_dm_26[], pl22_dm_25[],
	pl22_dm_25_loop[], pl22_dm_47[], pl22_dm_47_loop[], pl22_dm_48[], pl22_dm_48_loop[], pl22_own_00[],
	pl22_own_01[], pl22_own_01_loop[], pl22_own_18[], pl22_own_02[], pl22_own_03[], pl22_own_04[],
	pl22_own_11[], pl22_own_05[], pl22_own_06[], pl22_own_07[], pl22_own_08[], pl22_own_09[], pl22_own_10[],
	pl22_own_15[], pl22_own_19[], pl22_own_20[], pl22_own_21[], pl22_own_22[], pl22_own_25[], pl22_own_28[],
	pl22_own_26[], pl22_own_29[], pl22_own_27[], pl22_own_30[], pl22_own_31[], pl22_own_34[],
	pl22_own_34_loop[], pl22_own_37[], pl22_own_40[], pl22_own_43[], pl22_own_44[], pl22_own_45[],
	pl22_own_46[], pl22_own_47[], pl22_own_48[], pl22_own_53[], pl22_own_49[], pl22_own_49_loop[],
	pl22_own_50[], pl22_own_51[], pl22_own_14[], pl22_atck_00[], pl22_atck_01[], pl22_atck_02[],
	pl22_atck_03[], pl22_atck_04[], pl22_atck_05[], pl22_atck_06[], pl22_atck_07[], pl22_atck_08[],
	pl22_atck_09[], pl22_atck_31[], pl22_atck_10[], pl22_atck_11[], pl22_atck_30[], pl22_atck_12[],
	pl22_atck_13[], pl22_atck_14[], pl22_atck_15[], pl22_atck_16[], pl22_atck_17[], pl22_atck_18[],
	pl22_atck_18_loop[], pl22_atck_19[], pl22_atck_20[], pl22_atck_21[], pl22_atck_22[], pl22_atck_23[],
	pl22_nml_71[], pl22_nml_72[], pl22_ef_00[], pl22_ef_01[], pl22_ef_02[], pl22_ef_03[], pl22_ef_04[],
	pl22_ef_05[], pl22_ef_06[], pl22_ef_07[], pl22_ef_08[], pl22_ef_09[], pl22_shot_00[], pl22_shot_00_loop[],
	pl22_shot_01[], pl22_shot_01_loop[], pl22_shot_02[], pl22_shot_02_loop[], pl22_shot_09[],
	pl22_shot_09_loop[], pl22_shot_10[], pl22_unused_00[], pl22_shot_03[], pl22_shot_03_loop[], pl22_shot_06[],
	pl22_shot_06_loop[], pl22_shot_11[], pl22_shot_12[], pl22_shot_13[], pl22_shot_14[], pl22_shot_14_loop[],
	pl22_unused_01[];
extern const Sint32 *const pl22_unk_04[], *const pl22_nml_tbl[], *const pl22_own_tbl[], *const pl22_atck_tbl[],
	*const pl22_dm_tbl[], *const pl22_ef_tbl[], *const pl22_shot_tbl[];
extern const Sint32 *const *const pl22_grp_tbl[];
extern const void *const pl22_char_head[];

const void *const pl22_char_head[] = {
	pl22_grp_tbl, pl22_unk_04, pl22_shot_tbl, pl22_ef_tbl,
};

const Sint32 *const pl22_unk_04[] = {
	pl22_own_00, pl22_own_01, pl22_own_18, 0,
};

const Sint32 *const *const pl22_grp_tbl[] = {
	pl22_nml_tbl, pl22_dm_tbl, pl22_own_tbl, pl22_atck_tbl, pl22_nml_tbl, pl22_dm_tbl,
	pl22_own_tbl, pl22_atck_tbl, pl22_nml_tbl, pl22_dm_tbl, pl22_own_tbl, pl22_atck_tbl,
};

const Sint32 *const pl22_nml_tbl[] = {
	pl22_nml_00, pl22_nml_01, pl22_nml_02, pl22_nml_03, pl22_nml_04, pl22_nml_05,
	pl22_nml_06, pl22_nml_07, pl22_nml_08, pl22_nml_09, pl22_nml_10, pl22_nml_11,
	pl22_nml_12, pl22_nml_13, pl22_nml_14, pl22_nml_15, pl22_nml_16, pl22_nml_17,
	pl22_nml_18, pl22_nml_19, pl22_nml_20, pl22_nml_21, pl22_nml_22, pl22_nml_23,
	pl22_nml_24, pl22_nml_25, pl22_nml_26, pl22_nml_27, pl22_nml_28, pl22_nml_29,
	pl22_nml_30, pl22_nml_31, pl22_nml_32, pl22_nml_33, pl22_nml_34, pl22_nml_35,
	pl22_nml_36, pl22_nml_37, pl22_nml_38, pl22_nml_39, pl22_nml_40, pl22_nml_02,
	pl22_nml_42, pl22_nml_42, pl22_nml_44, pl22_nml_45, pl22_nml_44, pl22_nml_45,
	pl22_nml_44, pl22_nml_45, pl22_nml_50, pl22_nml_51, pl22_nml_52, pl22_nml_52,
	pl22_nml_54, pl22_nml_55, pl22_nml_56, pl22_nml_56, pl22_nml_50, pl22_nml_50,
	pl22_nml_00, pl22_nml_61, pl22_nml_62, pl22_nml_00, pl22_nml_64, pl22_nml_65,
	pl22_nml_66, pl22_nml_67, pl22_nml_68, pl22_nml_69, pl22_nml_70, pl22_nml_71,
	pl22_nml_72, pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00,
	pl22_nml_00, pl22_nml_00, pl22_nml_80, pl22_nml_81, pl22_nml_82, 0,
};

const Sint32 *const pl22_own_tbl[] = {
	pl22_own_00, pl22_own_01, pl22_own_02, pl22_own_03, pl22_own_04, pl22_own_05,
	pl22_own_06, pl22_own_07, pl22_own_08, pl22_own_09, pl22_own_10, pl22_own_11,
	pl22_own_11, pl22_own_11, pl22_own_14, pl22_own_15, pl22_own_15, pl22_own_15,
	pl22_own_18, pl22_own_19, pl22_own_20, pl22_own_21, pl22_own_22, pl22_own_22,
	pl22_own_22, pl22_own_25, pl22_own_26, pl22_own_27, pl22_own_28, pl22_own_29,
	pl22_own_30, pl22_own_31, pl22_own_31, pl22_own_31, pl22_own_34, pl22_own_34,
	pl22_own_34, pl22_own_37, pl22_own_37, pl22_own_37, pl22_own_40, pl22_own_40,
	pl22_own_40, pl22_own_43, pl22_own_44, pl22_own_45, pl22_own_46, pl22_own_47,
	pl22_own_48, pl22_own_49, pl22_own_50, pl22_own_51, pl22_nml_50, pl22_own_53,
	0,
};

const Sint32 *const pl22_atck_tbl[] = {
	pl22_atck_00, pl22_atck_01, pl22_atck_02, pl22_atck_03, pl22_atck_04, pl22_atck_05,
	pl22_atck_06, pl22_atck_07, pl22_atck_08, pl22_atck_09, pl22_atck_10, pl22_atck_11,
	pl22_atck_12, pl22_atck_13, pl22_atck_14, pl22_atck_15, pl22_atck_16, pl22_atck_17,
	pl22_atck_18, pl22_atck_19, pl22_atck_20, pl22_atck_21, pl22_atck_22, pl22_atck_23,
	pl22_atck_18, pl22_atck_19, pl22_atck_20, pl22_atck_21, pl22_atck_22, pl22_atck_23,
	pl22_atck_30, pl22_atck_31, pl22_nml_00, 0,
};

const Sint32 *const pl22_dm_tbl[] = {
	pl22_dm_00, pl22_dm_01, pl22_dm_02, pl22_dm_03, pl22_dm_04, pl22_dm_05,
	pl22_dm_06, pl22_dm_07, pl22_dm_08, pl22_dm_09, pl22_nml_21, pl22_nml_22,
	pl22_nml_23, pl22_nml_24, pl22_nml_25, pl22_nml_26, pl22_nml_27, pl22_nml_28,
	pl22_nml_29, pl22_dm_19, pl22_dm_20, pl22_dm_21, pl22_dm_22, pl22_dm_23,
	pl22_dm_24, pl22_dm_25, pl22_dm_26, pl22_dm_27, pl22_dm_19, pl22_dm_21,
	pl22_nml_30, pl22_nml_31, pl22_dm_32, pl22_dm_33, pl22_dm_34, pl22_dm_35,
	pl22_dm_36, pl22_dm_37, pl22_dm_37, pl22_dm_39, pl22_dm_39, pl22_dm_41,
	pl22_dm_42, pl22_nml_52, pl22_dm_44, pl22_dm_45, pl22_dm_46, pl22_dm_47,
	pl22_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl22_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,       88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 0: pl22_win0, pl22_appear3, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl22_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl22_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl22_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl22_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   105,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   106,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   106,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl22_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl22_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   114,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl22_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl22_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl22_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl22_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl22_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl22_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl22_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl22_nml_20[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl22_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   128,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   130,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   131,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   133,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl22_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   127,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl22_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl22_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl22_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl22_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl22_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl22_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl22_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   213,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl22_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   212,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_29_loop ),
};

const Sint32 pl22_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   213,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   212,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl22_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl22_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl22_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   217,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   218,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    1,   219,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   219,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl22_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   223,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   224,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   224,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl22_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   153,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl22_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_31_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl22_nml_62[] = {
	CG_FRAME(     3,          0,    0,    1,   537,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   538,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   541,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   542,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   542,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl22_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   125,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl22_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl22_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl22_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl22_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl22_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl22_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 36: pl22_appear0, vs14_appear1 */
const Sint32 pl22_nml_36[] = {
	CG_FRAME(     5,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   187, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   187, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 80: vs14_appear0 */
const Sint32 pl22_nml_80[] = {
	CG_FRAME(     7,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   372, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    1,   374, 0x3028,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(    14,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     5,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   381, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    2,   383, 0x3028,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    2,   391, 0x3028,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    14,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    10,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: pl22_appear0 */
const Sint32 pl22_nml_81[] = {
	CG_FRAME(     5,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   187, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   187, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_81_loop[] = {
	CG_FRAME(     6,          0,    0,    2,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    2,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_81_loop ),
};

/* nml 82: pl22_appear2 */
const Sint32 pl22_nml_82[] = {
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl22_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   148,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   149,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl22_nml_40[] = {
	CG_FRAME(     3,          0,    0,    0,   150,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

const Sint32 pl22_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204, 0x303c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   198, 0x303e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl22_nml_42[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   476,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   479,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   480,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   481,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   482,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   520,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   522,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   501,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   502,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   504,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   505,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   506,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   507,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   508,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   509,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_00 ),
};

const Sint32 pl22_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_01_loop ),
};

const Sint32 pl22_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl22_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   478,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_03_loop ),
};

const Sint32 pl22_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   479,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_04_loop ),
};

const Sint32 pl22_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   479,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl22_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   481,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   482,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   479,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_06_loop ),
};

const Sint32 pl22_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   484,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   484,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_07_loop ),
};

const Sint32 pl22_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   486,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   484,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_08_loop ),
};

const Sint32 pl22_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   486,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   487,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   484,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_09_loop ),
};

const Sint32 pl22_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   481,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl22_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   500,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl22_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl22_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl22_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   504,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl22_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   507,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl22_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl22_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   506,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl22_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   509,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl22_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   509,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl22_dm_27 ),
};

const Sint32 pl22_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   483,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   483,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_32_loop ),
};

const Sint32 pl22_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   481,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl22_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   502,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl22_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl22_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   225,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   226,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   227,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl22_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl22_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   169,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   170,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl22_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   543,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   544,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   493,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

const Sint32 pl22_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   488,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   489,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   490,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl22_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   499,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl22_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   500,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl22_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl22_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   502,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl22_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   503,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl22_dm_42 ),
};

const Sint32 pl22_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   500,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   510,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   104,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl22_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   516,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   517,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   518,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl22_dm_25[] = {
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl22_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   524,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   525,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   526,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   527,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   528,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   529,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   532, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   533,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   534,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   536, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl22_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   524,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   525,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   526,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   527,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   528,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   529,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   532, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   533,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   534,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   535, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_48_loop ),
};

/* own 0: pl22_nage0 */
const Sint32 pl22_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 1: pl22_K_nage0 */
const Sint32 pl22_own_01[] = {
	CG_FRAME(    15,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
};

const Sint32 pl22_own_01_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   466, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(    15, FRAME_LOOP,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_NEXT( pl22_own_01_loop ),
};

/* own 18: pl22_K_nage1 */
const Sint32 pl22_own_18[] = {
	CG_FRAME(    11,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl22_sp10 (2 + atck_level) */
const Sint32 pl22_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   373, 0x1025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    1,   374, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(    14,          0,    0,    0,   376,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     5,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
};

const Sint32 pl22_own_03[] = {
	CG_FRAME(     9,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   381, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382, 0x1025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x1025,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    2,   391, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    14,          0,    0,    0,   393,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    10,          0,    0,    0,   394,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

const Sint32 pl22_own_04[] = {
	CG_FRAME(    12,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   381, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382, 0x1025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x1025,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    2,   391, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    14,          0,    0,    0,   393,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    10,          0,    0,    0,   394,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

/* own 11: pl22_sp30 (11 + atck_level) */
const Sint32 pl22_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   380, 0x301e,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x1025,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    1,   383, 0x3028,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   384,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   385,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   387,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   389, 0x1025,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   390, 0x301f,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    2,   391, 0x3029,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    48,          0,    0,    0,   393,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   394,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,  75,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   397,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

/* own 5: pl22_sp00 (5 + atck_level) */
const Sint32 pl22_own_05[] = {
	CG_FRAME(     4,          0,    0,    1,   398, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,  50,   24,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   25,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    1,   403,     -1,  52,   25,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl22_own_06[] = {
	CG_FRAME(     5,          0,    0,    1,   398, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,   9,   26,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   27,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    1,   403,     -1,  52,   27,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl22_own_07[] = {
	CG_FRAME(     6,          0,    0,    1,   398, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,   9,   28,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   29,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    1,   403,     -1,  52,   57,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     7,          0,    0,    0,   404,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     3,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

/* own 8: pl22_sp20 (8 + atck_level) */
const Sint32 pl22_own_08[] = {
	CG_FRAME(     5,          0,    0,    1,   406, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x1054,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   410, 0x1025,  54,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   411,     -1,  54,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_09[] = {
	CG_FRAME(     5,          0,    0,    1,   406, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x1054,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   410, 0x1025,  54,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   411,     -1,  54,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_10[] = {
	CG_FRAME(     5,          0,    0,    1,   406, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   407,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409, 0x1054,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   410, 0x1025,  54,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   411,     -1,  54,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl22_sp22 (15 + atck_level), pl22_sp23 (15 + atck_level) */
const Sint32 pl22_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 19: pl22_sp70 (19 + atck_level) */
const Sint32 pl22_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416, 0x301d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   417, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,   51,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    2,   420,     -1,  74,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  62,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416, 0x301d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   417, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,   53,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    2,   420,     -1,  74,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  62,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416, 0x301d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   417, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,   55,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    2,   420,     -1,  74,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  62,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 22: pl22_sp72 (22 + atck_level) */
const Sint32 pl22_own_22[] = {
	CG_FRAME(     8,          0,    0,    0,   423, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 25: pl22_sp60 (25 + atck_level) */
const Sint32 pl22_own_25[] = {
	CG_FRAME(     1,          0,    0,    0,   425, 0x301c,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425, 0x1020,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 28: pl22_sp62 */
const Sint32 pl22_own_28[] = {
	CG_FRAME(     3,          0,    0,    1,   426,     -1,  56,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1020,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,  57,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429, 0x1020,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  58,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431, 0x1020,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,  59,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   433, 0x1020,  59,    0,   0,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_NEXT( pl22_own_28 ),
};

const Sint32 pl22_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   425, 0x301b,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425, 0x1020,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 29: pl22_sp62 */
const Sint32 pl22_own_29[] = {
	CG_FRAME(     3,          0,    0,    1,   426,     -1,  56,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1020,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,  57,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429, 0x1020,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  58,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431, 0x1020,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,  59,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   433, 0x1020,  59,    0,   0,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_NEXT( pl22_own_29 ),
};

const Sint32 pl22_own_27[] = {
	CG_FRAME(     7,          0,    0,    0,   425, 0x300b,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425, 0x1020,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl22_sp62 */
const Sint32 pl22_own_30[] = {
	CG_FRAME(     3,          0,    0,    1,   426,     -1,  56,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1020,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,  57,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429, 0x1020,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  58,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431, 0x1020,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,  59,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   433, 0x1020,  59,    0,   0,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_NEXT( pl22_own_30 ),
};

/* own 31: pl22_sp62; own 32: pl22_sp62; own 33: pl22_sp62 */
const Sint32 pl22_own_31[] = {
	CG_FRAME(     5,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 34: pl22_sp40 (34 + atck_level) */
const Sint32 pl22_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   425, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   425, 0x3022,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   425, 0x1020,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_34_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  69,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1020,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,  70,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429, 0x1020,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,  71,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431, 0x1020,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,  72,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   433, 0x1020,  72,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_own_34_loop ),
};

/* own 37: pl22_sp43 (37 + atck_level) */
const Sint32 pl22_own_37[] = {
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     2,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl22_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   381,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382, 0x1025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   383, 0x3028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    4,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    4,    0,   387,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x1025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     3,          0,    0,    2,   391, 0x3028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     3,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     2,          0,    4,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     1,          0,    4,    0,   395,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   395,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
};

/* own 43: pl22_sp44 (43 + atck_level) */
const Sint32 pl22_own_43[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    1,   398, 0x3023,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   399,     -1,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   400, 0x1025,  77,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,  78,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    1,   398, 0x3023,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,  50,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   70,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,  52,   70,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(    -1,          0,    0,    0,   403,     -1,  52,   70,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl22_own_44[] = {
#ifdef CVS2_REV2
	CG_FRAME(     5,          0,    0,    1,   398, 0x3023,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   399,     -1,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   400, 0x1025,  77,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,  78,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     5,          0,    0,    1,   398, 0x3023,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,   9,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   72,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  52,   72,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   403,     -1,  52,   72,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl22_own_45[] = {
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    0,    1,   398, 0x3023,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   399,     -1,  76,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   400, 0x1025,  77,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,  78,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     6,          0,    0,    1,   398, 0x3023,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,   9,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  52,   74,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     8,          0,    0,    0,   402,     -1,  52,   74,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   403,     -1,  52,   74,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

/* own 46: pl22_sp46 (46 + atck_level) */
const Sint32 pl22_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   417, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   420,     -1,  62,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   417, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    1,   420,     -1,  62,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  62,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   417, 0x302a,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    1,   420,     -1,  62,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   420,     -1,  62,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,  62,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl22_sp47 */
const Sint32 pl22_own_53[] = {
	CG_FRAME(     6,          0,    0,    0,   424, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 49: pl22_sp80 */
const Sint32 pl22_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   436, 0x3024,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437, 0x1022,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   438,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    1,   439, 0x3025,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     3,          0,    0,    0,   439, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
};

const Sint32 pl22_own_49_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   445,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_NEXT( pl22_own_49_loop ),
};

/* own 50: pl22_sp84 */
const Sint32 pl22_own_50[] = {
#ifdef CVS2_REV2
	CG_FRAME(    16,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    16,          0,    0,    0,   441,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 51: pl22_sp90 */
const Sint32 pl22_own_51[] = {
	CG_FRAME(     2,          0,    0,    1,   398, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   399,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   400, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401, 0x1050,   1,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402,     -1,  52,   79,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

/* own 14: pl22_sp50 */
const Sint32 pl22_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   172, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   228, 0x1120,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   229,     -1,  29,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   230,     -1,  29,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   231,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   231,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   254, 0x1120,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  30,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   256,     -1,  30,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   257,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   258,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   258,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   332,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333, 0x1221,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334,     -1,  31,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   336,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   332,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333, 0x1221,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334,     -1,  31,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   336,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_04[] = {
	CG_FRAME(     2,          7,    0,    0,   233,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  31,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,  31,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   238,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   260, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  32,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,  32,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   265,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   241, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,  33,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  33,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x1123,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  35,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  35,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   343,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x1224,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,  73,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   345,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   343,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x1224,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,  73,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   345,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 31: pl22_nml_k03 */
const Sint32 pl22_atck_31[] = {
	CG_FRAME(     5,          0,    0,    0,   346,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_10[] = {
	CG_FRAME(     2,          4,    0,    0,   246,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  39,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  39,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   252,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1325,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  42,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   279,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   287,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   288,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 30: pl22_nml_k02 */
const Sint32 pl22_atck_30[] = {
	CG_FRAME(     6,          0,    0,    0,   280,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   281,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   291, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   292,     -1,  40,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   293,     -1,  40,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   294,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     4,  FRAME_END,    0,    0,   294,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,  FRAME_END,    0,   -1,   294,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl22_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   295,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296, 0x1221,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,  41,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   302,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296, 0x1322,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  41,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   298,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   302,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   302,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   303, 0x1123,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  43,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   305,     -1,  43,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   306,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   307,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   308,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   308,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_16[] = {
	CG_FRAME(     3,          4,    0,    0,   357,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1224,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  43,   36,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,  43,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310, 0x1325,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   311, 0x1430,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   312,     -1,  44,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   313,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   316, 0x1120,   3,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,  45,   13,   4,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   318,     -1,  45,   13,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   102,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   103,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_18_loop[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   104,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320, 0x1221,   3,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   321,     -1,  46,   63,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    0,    0,   322,     -1,  46,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     6,          0,    0,    0,   322,     -1,  46,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     5,          0,    0,    0,   323,     -1,   3,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   103,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_atck_18_loop ),
};

const Sint32 pl22_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320, 0x1322,   3,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   321,     -1,  46,   15,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     7,          0,    0,    0,   322,     -1,  46,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     7,          0,    0,    0,   322,     -1,  46,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     6,          0,    0,    0,   323,     -1,   3,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   102,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   103,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_atck_18_loop ),
};

const Sint32 pl22_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   324, 0x1123,   3,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  47,   14,   4,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   326,     -1,  47,   14,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,   3,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   102,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   103,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_atck_18_loop ),
};

const Sint32 pl22_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  48,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366, 0x1224,  48,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  67,   38,   4,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   368,     -1,  67,   38,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   369,     -1,  67,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   370,     -1,  67,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_atck_18_loop ),
};

const Sint32 pl22_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  48,    0,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328, 0x1325,  48,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  49,   16,   4,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330,     -1,  49,   16,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  49,    0,   3,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   103,     -1,   3,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_atck_18_loop ),
};

/* nml 71: sake_atck_set */
const Sint32 pl22_nml_71[] = {
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  32,   60,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,  32,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   265,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl22_nml_72[] = {
	CG_FRAME(     2,          0,    0,    0,   246,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  39,   61,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  39,   61,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   252,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl22_ef_tbl[] = {
	pl22_ef_00, pl22_ef_01, pl22_ef_02, pl22_ef_03, pl22_ef_04, pl22_ef_05,
	pl22_ef_06, pl22_ef_07, pl22_ef_08, pl22_ef_09, 0,
};

const Sint32 pl22_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl22_ef_01[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl22_ef_02[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl22_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    40,     -1 ),
	CG_NEXT( pl22_ef_03 ),
};

const Sint32 pl22_ef_04[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl22_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     7,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl22_ef_06[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    25,     -1 ),
	CG_NEXT( pl22_ef_06 ),
};

const Sint32 pl22_ef_07[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    65,     -1 ),
	CG_NEXT( pl22_ef_07 ),
};

const Sint32 pl22_ef_08[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    32,     -1 ),
	CG_NEXT( pl22_ef_08 ),
};

const Sint32 pl22_ef_09[] = {
	CG_EF_FRAME(     2,          0,    0,    1,    49,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 *const pl22_shot_tbl[] = {
	pl22_shot_00, pl22_shot_01, pl22_shot_02, pl22_shot_03, pl22_shot_03, pl22_shot_03,
	pl22_shot_06, pl22_shot_06, pl22_shot_06, pl22_shot_09, pl22_shot_10, pl22_shot_11,
	pl22_shot_12, pl22_shot_13, pl22_shot_14, 0,
};

const Sint32 pl22_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_00_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_00_loop ),
};

const Sint32 pl22_shot_01[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_01_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_01_loop ),
};

const Sint32 pl22_shot_02[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_02_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_02_loop ),
};

const Sint32 pl22_shot_09[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_09_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_09_loop ),
};

const Sint32 pl22_shot_10[] = {
	CG_FRAME(    30,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_unused_00[] = {	/* nothing reaches it */
	0x00005648,
};

const Sint32 pl22_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_03_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_03_loop ),
};

const Sint32 pl22_shot_06[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   2,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_06_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   2,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_06_loop ),
};

const Sint32 pl22_shot_11[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_11 ),
};

const Sint32 pl22_shot_12[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_12 ),
};

const Sint32 pl22_shot_13[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_13 ),
};

const Sint32 pl22_shot_14[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_14_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_14_loop ),
};

const Sint32 pl22_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

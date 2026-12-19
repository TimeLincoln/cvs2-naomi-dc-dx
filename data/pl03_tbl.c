/* Guile (fighter 03): the animations, PL03_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl03_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl03_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl03.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl03_GROUP_tbl     a group's animations
   pl03_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl03_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl03_shot_NN, pl03_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl03_unused_NN     frames that nothing reaches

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

extern const Sint32 pl03_nml_00[], pl03_nml_01[], pl03_nml_02[], pl03_nml_03[], pl03_nml_04[], pl03_nml_05[],
	pl03_nml_06[], pl03_nml_06_loop[], pl03_nml_07[], pl03_nml_08[], pl03_nml_09[], pl03_nml_09_loop[],
	pl03_nml_10[], pl03_nml_11[], pl03_nml_12[], pl03_nml_12_loop[], pl03_nml_13[], pl03_nml_14[],
	pl03_nml_15[], pl03_nml_15_loop[], pl03_nml_16[], pl03_nml_16_loop[], pl03_nml_17[], pl03_nml_17_loop[],
	pl03_nml_18[], pl03_nml_51[], pl03_nml_19[], pl03_nml_19_loop[], pl03_nml_20[], pl03_nml_20_loop[],
	pl03_nml_62[], pl03_nml_62_loop[], pl03_nml_32[], pl03_nml_34[], pl03_nml_38[], pl03_nml_37[],
	pl03_nml_33[], pl03_nml_35[], pl03_nml_39[], pl03_nml_39_loop[], pl03_nml_40[], pl03_nml_69[],
	pl03_nml_70[], pl03_nml_67[], pl03_nml_68[], pl03_nml_30[], pl03_nml_30_loop[], pl03_nml_21[],
	pl03_nml_22[], pl03_nml_23[], pl03_nml_23_loop[], pl03_nml_24[], pl03_nml_25[], pl03_nml_26[],
	pl03_nml_26_loop[], pl03_nml_27[], pl03_nml_28[], pl03_nml_29[], pl03_nml_29_loop[], pl03_nml_64[],
	pl03_nml_65[], pl03_nml_66[], pl03_nml_36[], pl03_nml_81[], pl03_nml_80[], pl03_nml_44[], pl03_nml_45[],
	pl03_nml_46[], pl03_nml_47[], pl03_nml_42[], pl03_dm_00[], pl03_dm_01[], pl03_dm_01_loop[], pl03_dm_02[],
	pl03_dm_02_loop[], pl03_dm_03[], pl03_dm_03_loop[], pl03_dm_04[], pl03_dm_04_loop[], pl03_dm_05[],
	pl03_dm_05_loop[], pl03_dm_06[], pl03_dm_06_loop[], pl03_dm_07[], pl03_dm_07_loop[], pl03_dm_08[],
	pl03_dm_08_loop[], pl03_dm_09[], pl03_dm_09_loop[], pl03_dm_34[], pl03_dm_19[], pl03_dm_19_loop[],
	pl03_dm_20[], pl03_dm_21[], pl03_dm_22[], pl03_dm_27[], pl03_dm_32[], pl03_dm_33[], pl03_dm_33_loop[],
	pl03_dm_23[], pl03_dm_23_loop[], pl03_dm_36[], pl03_dm_37[], pl03_dm_39[], pl03_dm_41[], pl03_dm_42[],
	pl03_nml_61[], pl03_nml_52[], pl03_dm_44[], pl03_dm_35[], pl03_dm_45[], pl03_dm_46[], pl03_dm_24[],
	pl03_dm_24_loop[], pl03_dm_26[], pl03_dm_25[], pl03_dm_25_loop[], pl03_dm_47[], pl03_dm_47_loop[],
	pl03_dm_48[], pl03_dm_48_loop[], pl03_atck_00[], pl03_atck_00_loop[], pl03_atck_02[], pl03_atck_02_loop[],
	pl03_atck_03[], pl03_atck_03_loop[], pl03_atck_04[], pl03_atck_04_loop[], pl03_atck_05[],
	pl03_atck_05_loop[], pl03_atck_30[], pl03_atck_30_loop[], pl03_atck_06[], pl03_atck_06_loop[],
	pl03_atck_08[], pl03_atck_08_loop[], pl03_atck_09[], pl03_atck_09_loop[], pl03_atck_10[],
	pl03_atck_10_loop[], pl03_atck_35[], pl03_atck_11[], pl03_atck_11_loop[], pl03_atck_36[], pl03_atck_32[],
	pl03_atck_32_loop[], pl03_atck_12[], pl03_atck_12_loop[], pl03_atck_13[], pl03_atck_13_loop[],
	pl03_atck_14[], pl03_atck_14_loop[], pl03_atck_15[], pl03_atck_15_loop[], pl03_atck_16[],
	pl03_atck_16_loop[], pl03_atck_17[], pl03_atck_17_loop[], pl03_atck_18[], pl03_atck_18_loop[],
	pl03_atck_19[], pl03_atck_19_loop[], pl03_atck_20[], pl03_atck_20_loop[], pl03_atck_21[],
	pl03_atck_21_loop[], pl03_atck_22[], pl03_atck_22_loop[], pl03_atck_23[], pl03_atck_23_loop[],
	pl03_atck_24[], pl03_atck_24_loop[], pl03_atck_25[], pl03_atck_25_loop[], pl03_atck_26[],
	pl03_atck_26_loop[], pl03_atck_27[], pl03_atck_27_loop[], pl03_atck_28[], pl03_atck_28_loop[],
	pl03_atck_29[], pl03_atck_29_loop[], pl03_nml_71[], pl03_nml_72[], pl03_nml_72_loop[], pl03_own_00[],
	pl03_own_01[], pl03_nml_59[], pl03_nml_59_loop[], pl03_own_04[], pl03_own_04_loop[], pl03_nml_58[],
	pl03_own_05[], pl03_own_06[], pl03_own_06_loop[], pl03_own_07[], pl03_own_07_loop[], pl03_unused_00[],
	pl03_own_34[], pl03_own_08[], pl03_own_08_loop[], pl03_own_20[], pl03_own_20_loop[], pl03_own_40[],
	pl03_own_33[], pl03_own_11[], pl03_own_11_loop[], pl03_own_13[], pl03_own_13_loop[], pl03_own_15[],
	pl03_own_15_loop[], pl03_own_12[], pl03_own_30[], pl03_own_23[], pl03_own_23_loop[], pl03_own_24[],
	pl03_own_24_loop[], pl03_own_25[], pl03_own_25_loop[], pl03_own_27[], pl03_own_27_loop[], pl03_own_28[],
	pl03_own_28_loop[], pl03_own_26[], pl03_own_26_loop[], pl03_own_29[], pl03_own_29_loop[], pl03_own_17[],
	pl03_own_18[], pl03_nml_54[], pl03_nml_55[], pl03_nml_56[], pl03_own_19[], pl03_atck_33[], pl03_atck_34[],
	pl03_own_37[], pl03_own_38[], pl03_own_39[], pl03_ef_00[], pl03_ef_01[], pl03_ef_02[], pl03_ef_03[],
	pl03_ef_04[], pl03_ef_05[], pl03_ef_06[], pl03_ef_09[], pl03_ef_11[], pl03_ef_12[], pl03_shot_00[],
	pl03_shot_00_loop[], pl03_shot_01[], pl03_shot_01_loop[], pl03_shot_02[], pl03_shot_02_loop[],
	pl03_shot_06[], pl03_shot_03[], pl03_shot_04[], pl03_shot_05[], pl03_shot_07[], pl03_shot_08[],
	pl03_shot_09[];
extern const Sint32 *const pl03_unk_04[], *const pl03_nml_tbl[], *const pl03_atck_tbl[], *const pl03_own_tbl[],
	*const pl03_dm_tbl[], *const pl03_ef_tbl[], *const pl03_shot_tbl[];
extern const Sint32 *const *const pl03_grp_tbl[];
extern const void *const pl03_char_head[];

const void *const pl03_char_head[] = {
	pl03_grp_tbl, pl03_unk_04, pl03_shot_tbl, pl03_ef_tbl,
};

const Sint32 *const pl03_unk_04[] = {
	pl03_own_00, pl03_own_01, pl03_nml_58, pl03_nml_59, pl03_own_04, 0,
};

const Sint32 *const *const pl03_grp_tbl[] = {
	pl03_nml_tbl, pl03_dm_tbl, pl03_own_tbl, pl03_atck_tbl, pl03_nml_tbl, pl03_dm_tbl,
	pl03_own_tbl, pl03_atck_tbl, pl03_nml_tbl, pl03_dm_tbl, pl03_own_tbl, pl03_atck_tbl,
};

const Sint32 *const pl03_nml_tbl[] = {
	pl03_nml_00, pl03_nml_01, pl03_nml_02, pl03_nml_03, pl03_nml_04, pl03_nml_05,
	pl03_nml_06, pl03_nml_07, pl03_nml_08, pl03_nml_09, pl03_nml_10, pl03_nml_11,
	pl03_nml_12, pl03_nml_13, pl03_nml_14, pl03_nml_15, pl03_nml_16, pl03_nml_17,
	pl03_nml_18, pl03_nml_19, pl03_nml_20, pl03_nml_21, pl03_nml_22, pl03_nml_23,
	pl03_nml_24, pl03_nml_25, pl03_nml_26, pl03_nml_27, pl03_nml_28, pl03_nml_29,
	pl03_nml_30, pl03_nml_30, pl03_nml_32, pl03_nml_33, pl03_nml_34, pl03_nml_35,
	pl03_nml_36, pl03_nml_37, pl03_nml_38, pl03_nml_39, pl03_nml_40, pl03_nml_02,
	pl03_nml_42, pl03_nml_42, pl03_nml_44, pl03_nml_45, pl03_nml_46, pl03_nml_47,
	pl03_nml_46, pl03_nml_47, pl03_nml_00, pl03_nml_51, pl03_nml_52, pl03_nml_52,
	pl03_nml_54, pl03_nml_55, pl03_nml_56, pl03_nml_56, pl03_nml_58, pl03_nml_59,
	pl03_nml_00, pl03_nml_61, pl03_nml_62, pl03_nml_00, pl03_nml_64, pl03_nml_65,
	pl03_nml_66, pl03_nml_67, pl03_nml_68, pl03_nml_69, pl03_nml_70, pl03_nml_71,
	pl03_nml_72, pl03_nml_00, pl03_nml_00, pl03_nml_00, pl03_nml_00, pl03_nml_00,
	pl03_nml_00, pl03_nml_00, pl03_nml_80, pl03_nml_81, 0,
};

const Sint32 *const pl03_atck_tbl[] = {
	pl03_atck_00, pl03_atck_00, pl03_atck_02, pl03_atck_03, pl03_atck_04, pl03_atck_05,
	pl03_atck_06, pl03_atck_06, pl03_atck_08, pl03_atck_09, pl03_atck_10, pl03_atck_11,
	pl03_atck_12, pl03_atck_13, pl03_atck_14, pl03_atck_15, pl03_atck_16, pl03_atck_17,
	pl03_atck_18, pl03_atck_19, pl03_atck_20, pl03_atck_21, pl03_atck_22, pl03_atck_23,
	pl03_atck_24, pl03_atck_25, pl03_atck_26, pl03_atck_27, pl03_atck_28, pl03_atck_29,
	pl03_atck_30, pl03_atck_09, pl03_atck_32, pl03_atck_33, pl03_atck_34, pl03_atck_35,
	pl03_atck_36, 0,
};

const Sint32 *const pl03_own_tbl[] = {
	pl03_own_00, pl03_own_01, pl03_nml_58, pl03_nml_59, pl03_own_04, pl03_own_05,
	pl03_own_06, pl03_own_07, pl03_own_08, pl03_own_08, pl03_own_08, pl03_own_11,
	pl03_own_12, pl03_own_13, pl03_own_12, pl03_own_15, pl03_own_12, pl03_own_17,
	pl03_own_18, pl03_own_19, pl03_own_20, pl03_own_20, pl03_own_20, pl03_own_23,
	pl03_own_24, pl03_own_25, pl03_own_26, pl03_own_27, pl03_own_28, pl03_own_29,
	pl03_own_30, pl03_own_30, pl03_own_30, pl03_own_33, pl03_own_34, pl03_own_34,
	pl03_own_34, pl03_own_37, pl03_own_38, pl03_own_39, pl03_own_40, 0,
};

const Sint32 *const pl03_dm_tbl[] = {
	pl03_dm_00, pl03_dm_01, pl03_dm_02, pl03_dm_03, pl03_dm_04, pl03_dm_05,
	pl03_dm_06, pl03_dm_07, pl03_dm_08, pl03_dm_09, pl03_nml_21, pl03_nml_22,
	pl03_nml_23, pl03_nml_24, pl03_nml_25, pl03_nml_26, pl03_nml_27, pl03_nml_28,
	pl03_nml_29, pl03_dm_19, pl03_dm_20, pl03_dm_21, pl03_dm_22, pl03_dm_23,
	pl03_dm_24, pl03_dm_25, pl03_dm_26, pl03_dm_27, pl03_dm_19, pl03_dm_21,
	pl03_nml_30, pl03_nml_30, pl03_dm_32, pl03_dm_33, pl03_dm_34, pl03_dm_35,
	pl03_dm_36, pl03_dm_37, pl03_dm_37, pl03_dm_39, pl03_dm_39, pl03_dm_41,
	pl03_dm_42, pl03_nml_52, pl03_dm_44, pl03_dm_45, pl03_dm_46, pl03_dm_47,
	pl03_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl03_win0, pl03_appear2, pl03_appear191, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl03_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl03_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl03_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl03_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl03_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    81,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl03_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl03_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl03_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   114,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl03_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl03_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl03_nml_18[] = {
	CG_FRAME(    16,          0,    0,    0,    95,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    98,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl03_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl03_nml_19[] = {
	CG_FRAME(     8,          0,    0,    0,    99,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   107,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl03_nml_20[] = {
	CG_FRAME(     8,          0,    0,    0,   107,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    99,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_20_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl03_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   116,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    81,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    82,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    81,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl03_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   131,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl03_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 38: rate_run1 */
const Sint32 pl03_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl03_nml_37[] = {
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   138,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl03_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl03_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl03_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl03_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 69: max_start_set */
const Sint32 pl03_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl03_nml_70[] = {
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl03_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   159,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,       0x0d,    0,    1,   159,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,  FRAME_END,    0,    0,   159,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl03_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   295,     -1,  11,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   295,     -1,  11,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   295,     -1,  11,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set; dm 31: pl_dm51 */
const Sint32 pl03_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   160,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   161,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   32,    0,   162,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_30_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl03_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl03_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl03_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl03_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl03_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl03_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl03_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   221,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   222,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl03_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   221,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   221,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_29_loop ),
};

const Sint32 pl03_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   232,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   233,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   232,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   235,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 36: pl03_appear0 */
const Sint32 pl03_nml_36[] = {
	CG_FRAME(    32,          0,    0,    0,   177,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178, 0x1023,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   185,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178, 0x1023,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   185,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   177,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   175,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    76,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_81[] = {
	CG_FRAME(    14,          0,    0,    0,    76,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   216,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   215,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,  FRAME_END,    0,    0,   214,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl03_appear190 */
const Sint32 pl03_nml_80[] = {
	CG_FRAME(   102,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x3018,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     3,          0,    0,    1,   391, 0x3028,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(    17,          0,    0,    0,   392,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 44: pl03_win2 (44 + win_pause_no) */
const Sint32 pl03_nml_44[] = {
	CG_FRAME(     5,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   189,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   190,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   191,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   201,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   207,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_46[] = {
	CG_FRAME(     5,          0,    0,    0,   175, 0x3012,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   213,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_47[] = {
	CG_FRAME(     5,          0,    0,    0,   214, 0x3013,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   217,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   218,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   219,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   220,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl03_nml_42[] = {
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   443,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   442,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   420,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_00 ),
};

const Sint32 pl03_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl03_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   412,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_01_loop ),
};

const Sint32 pl03_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl03_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   412,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl03_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   415,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl03_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   412,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_03_loop ),
};

const Sint32 pl03_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl03_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   416,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl03_dm_04_loop ),
};

const Sint32 pl03_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   418,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl03_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   416,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl03_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl03_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   419,     -1,  81,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl03_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   416,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl03_dm_06_loop ),
};

const Sint32 pl03_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl03_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   421,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl03_dm_07_loop ),
};

const Sint32 pl03_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl03_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   421,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl03_dm_08_loop ),
};

const Sint32 pl03_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   424,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl03_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   421,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl03_dm_09_loop ),
};

const Sint32 pl03_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   418,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl03_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   430,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl03_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   431,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl03_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl03_dm_20[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   434,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl03_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl03_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl03_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   436,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   454,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl03_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   437,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl03_dm_27 ),
};

const Sint32 pl03_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   420,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

const Sint32 pl03_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   418,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl03_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   432,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl03_dm_33_loop ),
};

const Sint32 pl03_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   427,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   432,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_23_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl03_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   429,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl03_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   430,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl03_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   431,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl03_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl03_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   433,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl03_dm_42 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl03_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   109,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   237,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl03_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   127,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   172,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl03_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   172,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl03_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   222,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   469,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   470,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   425,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   454,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_27 ),
};

const Sint32 pl03_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   430,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   439,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    96,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_24_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    95,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl03_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   442,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   443,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   444,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   443,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl03_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl03_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   413,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   449,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   451,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   437,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl03_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   413,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   449,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   451,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   437,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_dm_48_loop ),
};

const Sint32 pl03_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   238, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   239,     -1,  94,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   240,     -1,  94,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   238,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_00_loop ),
};

const Sint32 pl03_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   324,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325, 0x1221, 103,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   327,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_02_loop ),
};

const Sint32 pl03_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   334, 0x1221,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,  17,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  17,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   338,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   264,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_03_loop ),
};

const Sint32 pl03_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   241, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   242,     -1,  19,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   243,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   244,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_04_loop ),
};

const Sint32 pl03_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1322,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   260,     -1,  22,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   261,     -1,  22,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_05_loop ),
};

const Sint32 pl03_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312, 0x1322,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  26,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_30_loop ),
};

const Sint32 pl03_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   249,     -1,  95,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   248,     -1,  95,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   247,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_06_loop ),
};

const Sint32 pl03_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329, 0x1224,  24,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,  25,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_08_loop ),
};

const Sint32 pl03_atck_09[] = {
	CG_FRAME(     4,          0,    0,    1,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350, 0x1224,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  30,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82, 0x1436,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_09_loop ),
};

const Sint32 pl03_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   250,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252, 0x1325,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,  45,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,  45,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_10_loop ),
};

const Sint32 pl03_atck_35[] = {
	CG_FRAME(     3,          0,    0,    0,   355,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356, 0x1325,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,  33,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   265,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267, 0x1325,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,  47,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   269,     -1,  47,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_11_loop ),
};

const Sint32 pl03_atck_36[] = {
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,  40,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   366,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_32[] = {
	CG_FRAME(     3,          0,    0,    0,    99,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   100,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   101,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   102,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320, 0x1325,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   321,     -1,  37,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   105,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   106,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   107, 0x1436,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   107,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_32_loop ),
};

const Sint32 pl03_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   274, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   275,     -1,  96,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   276,     -1,  96,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   276,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_12_loop ),
};

const Sint32 pl03_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   339, 0x1221,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   340,     -1,  48,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   339,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_13_loop ),
};

const Sint32 pl03_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   283,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,  49,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   279,     -1,  49,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   282,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_14_loop ),
};

const Sint32 pl03_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   284,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   286,     -1,  50,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   285,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   284,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   284,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_15_loop ),
};

const Sint32 pl03_atck_16[] = {
	CG_FRAME(     3,          0,    0,    0,   342,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343, 0x1224,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,  52,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   346,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_16_loop ),
};

const Sint32 pl03_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   287,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   289,     -1,  54,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   291,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   292,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   342,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,  56,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   346,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   346,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_17_loop ),
};

const Sint32 pl03_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   3,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294, 0x1120,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   295,     -1,  57,   21,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   3,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   3,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_18_loop ),
};

const Sint32 pl03_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  93,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294, 0x1221,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   295,     -1,  57,   22,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  93,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_19_loop ),
};

const Sint32 pl03_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  93,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294, 0x1322,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   295,     -1,  57,   23,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  93,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_20_loop ),
};

const Sint32 pl03_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  58,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298, 0x1123,  59,    0,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   299,     -1,  60,   24,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  59,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_21_loop ),
};

const Sint32 pl03_atck_22[] = {
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  58,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   368, 0x1224,  61,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,  62,   25,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  62,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  61,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372,     -1,  58,    0,   3,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_22_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_22_loop ),
};

const Sint32 pl03_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   301,     -1,  93,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302, 0x1325,  63,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,  64,   26,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  64,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  63,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_23_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_23_loop ),
};

const Sint32 pl03_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  93,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294, 0x1120,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   295,     -1,  57,   27,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  93,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_24_loop ),
};

const Sint32 pl03_atck_25[] = {
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  93,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307, 0x1221,  93,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   308,     -1,  98,   28,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  93,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_25_loop ),
};

const Sint32 pl03_atck_26[] = {
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  57,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307, 0x1322,  57,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,  98,   29,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  93,    0,   3,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_26_loop ),
};

const Sint32 pl03_atck_27[] = {
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  99,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373, 0x1123,  99,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   310,     -1,  99,   30,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  99,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_27_loop ),
};

const Sint32 pl03_atck_28[] = {
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  93,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373, 0x1224,  93,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   374,     -1,  65,   31,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  65,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_28_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_28_loop ),
};

const Sint32 pl03_atck_29[] = {
	CG_FRAME(     3,          0,    0,    0,   301,     -1,  93,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302, 0x1325,  63,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,  64,   32,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  64,    0,   3,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  63,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    96,     -1,  93,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_29_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    95,     -1,  93,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_atck_29_loop ),
};

/* nml 71: sake_atck_set */
const Sint32 pl03_nml_71[] = {
	CG_FRAME(     4,          0,    0,    0,   241, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   242,     -1,  19,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   243,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   244,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl03_nml_72[] = {
	CG_FRAME(     4,          0,    0,    1,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350, 0x1224,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  30,  103,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82, 0x1436,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_nml_72_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_nml_72_loop ),
};

/* own 0: pl03_nage0 */
const Sint32 pl03_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   394,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   395,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   397, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   398,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 1: pl03_nage0 */
const Sint32 pl03_own_01[] = {
	CG_FRAME(    15,          0,    0,    0,   401,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404, 0x300d,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405, 0x1005,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   405,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,   -1,   405,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 59: pl_nage_on; own 3: pl03_jnage0 */
const Sint32 pl03_nml_59[] = {
	CG_FRAME(    15,          0,    0,    1,   411,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   411,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   411,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
};

const Sint32 pl03_nml_59_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   411,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_NEXT( pl03_nml_59_loop ),
};

/* own 4: pl03_jnagek2 */
const Sint32 pl03_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,    82, 0x300d,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,    82,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_04_loop ),
};

/* nml 58: pl_nage_on; own 2: pl03_jnage0 */
const Sint32 pl03_nml_58[] = {
	CG_FRAME(    15,          0,    0,    0,   407,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   409,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   410,     -1,   3,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_05[] = {
	CG_FRAME(     2,          0,    0,    0,   119,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   120,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   120,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_06[] = {
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  26,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_06_loop ),
};

const Sint32 pl03_own_07[] = {
	CG_FRAME(     2,          0,    0,    1,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  30,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_07_loop ),
};

const Sint32 pl03_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     1,  FRAME_END,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_34[] = {
	CG_FRAME(     2,          0,    0,   16,   265,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   16,   266,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   269,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   16,   250,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 8: pl03_sp10 (8 + atck_level) */
const Sint32 pl03_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390, 0x3018,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     3,          0,    0,    1,   391, 0x3028,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(    21,          0,    0,    0,   392,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    76,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_08_loop ),
};

/* own 20: pl03_sp50 (20 + atck_level) */
const Sint32 pl03_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   388, 0x301a,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x301b,  66,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390, 0x302a,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
};

const Sint32 pl03_own_20_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   391,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   392,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_NEXT( pl03_own_20_loop ),
};

/* own 40: pl03_sp54 */
const Sint32 pl03_own_40[] = {
	CG_FRAME(    23,          0,    0,    0,   392,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl03_sp60 */
const Sint32 pl03_own_33[] = {
	CG_FRAME(     2,          0,    0,    0,   348,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   311,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312, 0x1322,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  26,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_11[] = {
	CG_FRAME(     2,          0,    0,    1,   375, 0x3019, 104,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x3029, 104,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1, 104,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1, 104,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1, 104,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  70,   42,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  71,   43,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_11_loop ),
};

const Sint32 pl03_own_13[] = {
	CG_FRAME(     3,          0,    0,    1,   375, 0x3019, 105,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x3029, 105,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377,     -1, 105,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   378,     -1, 105,   44,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   45,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   45,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  70,   46,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  71,   47,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_13_loop ),
};

const Sint32 pl03_own_15[] = {
	CG_FRAME(     4,          0,    0,    1,   375, 0x3019,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376, 0x3029,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   9,   48,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   49,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   49,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  70,   50,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382,     -1,  71,   51,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_15_loop ),
};

const Sint32 pl03_own_12[] = {
	CG_FRAME(     7,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl03_sp28 (30 + atck_level) */
const Sint32 pl03_own_30[] = {
	CG_FRAME(     7,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 23: pl03_sp20 (23 + atck_level) */
const Sint32 pl03_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,   -1,    1,   375, 0x300b,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   376, 0x301c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  70,   55,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  71,   54,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_23_loop ),
};

const Sint32 pl03_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,   -1,    1,   375, 0x300b,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   376, 0x301c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   60,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   61,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   61,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  70,   63,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  71,   62,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_24_loop ),
};

const Sint32 pl03_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,   -1,    1,   375, 0x300b,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   376, 0x301c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   68,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  70,   71,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  71,   70,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_25_loop ),
};

/* own 27: pl03_sp26 (27 + atck_level) */
const Sint32 pl03_own_27[] = {
	CG_FRAME(     2,          0,    0,    1,   375,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376, 0x301e,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   56,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   57,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   57,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  70,   59,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  71,   58,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_27_loop ),
};

const Sint32 pl03_own_28[] = {
	CG_FRAME(     2,          0,    0,    1,   375,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376, 0x301e,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   64,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   65,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   65,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  70,   67,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  71,   66,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_28_loop ),
};

/* own 26: pl03_sp24 */
const Sint32 pl03_own_26[] = {
	CG_FRAME(     2,          0,    0,    1,   375,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376, 0x301d,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   72,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  70,   75,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  71,   74,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_26_loop ),
};

const Sint32 pl03_own_29[] = {
	CG_FRAME(     2,          0,    0,    1,   375,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376, 0x301e,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x3029,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,   76,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,  69,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  70,   79,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  71,   78,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   386,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_own_29_loop ),
};

/* own 17: pl03_sp40 */
const Sint32 pl03_own_17[] = {
	CG_FRAME(     5,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187, 0x1023,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   150,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   151,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl03_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl03_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl03_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,   152,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   153,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   154,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   155,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_atck_33[] = {
	CG_FRAME(     2,          0,    1,    0,   375,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   316, 0x1123,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   317,     -1,  28,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   318,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   318,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 34: pl03_nml_k06 */
const Sint32 pl03_atck_34[] = {
	CG_FRAME(    13,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 37: pl03_sp30 (37 + atck_level) */
const Sint32 pl03_own_37[] = {
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   324, 0x300f,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3008,   1,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351, 0x3009,  30,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312, 0x1022,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   313, 0x300b,  26,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_38[] = {
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   324, 0x300f,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3008,   1,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334, 0x1022,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   335, 0x3009,  17,   91,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  17,   92,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   337,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351, 0x300a,  30,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312, 0x1022,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   313, 0x300b,  26,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_own_39[] = {
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   324, 0x300f,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3008,   1,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334, 0x1022,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   335, 0x3009,  17,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  17,   97,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   337,     -1,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   241, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242, 0x300a,  19,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243,     -1,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,  19,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351, 0x3008,  30,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312, 0x1022,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313, 0x300b,  26,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   314,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl03_ef_tbl[] = {
	pl03_ef_00, pl03_ef_01, pl03_ef_02, pl03_ef_03, pl03_ef_04, pl03_ef_05,
	pl03_ef_06, pl03_ef_06, pl03_ef_06, pl03_ef_09, pl03_ef_09, pl03_ef_11,
	pl03_ef_12, pl03_ef_00, pl03_ef_00, pl03_ef_00, pl03_ef_00, pl03_ef_00,
	pl03_ef_00, pl03_ef_00, pl03_ef_00, 0,
};

const Sint32 pl03_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl03_ef_01[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     0,     -1 ),
};

const Sint32 pl03_ef_02[] = {
	CG_EF_FRAME(     1,          0,    0,    1,     1,     -1 ),
};

const Sint32 pl03_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    1,     2,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    1,    -1,     -1 ),
};

const Sint32 pl03_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl03_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl03_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl03_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl03_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl03_ef_12[] = {
	CG_FRAME(     3,          0,    0,    0,     5,     -1, 255,   64,   0,     0, 255,    -1,  -1,      255,   255,     64,    0,     0 ),
	0xffffffff,
};

const Sint32 *const pl03_shot_tbl[] = {
	pl03_shot_00, pl03_shot_01, pl03_shot_02, pl03_shot_03, pl03_shot_04, pl03_shot_05,
	pl03_shot_06, pl03_shot_07, pl03_shot_08, pl03_shot_09, 0,
};

const Sint32 pl03_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_00_loop ),
};

const Sint32 pl03_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_01_loop ),
};

const Sint32 pl03_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_02_loop ),
};

const Sint32 pl03_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   1,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    59,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_03 ),
};

const Sint32 pl03_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    59,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_04 ),
};

const Sint32 pl03_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    59,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl03_shot_05 ),
};

const Sint32 pl03_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   1,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   2,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   1,        0,     0,      0,    0,     0 ),
};

const Sint32 pl03_shot_09[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   1,        0,     0,      0,    0,     0 ),
};

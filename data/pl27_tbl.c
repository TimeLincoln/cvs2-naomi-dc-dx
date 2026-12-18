/* Chang Koehan (fighter 39): the animations, PL27_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl27_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl27_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl27.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl27_GROUP_tbl     a group's animations
   pl27_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl27_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl27_shot_NN, pl27_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl27_unused_NN     frames that nothing reaches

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

extern const Sint32 pl27_nml_31[], pl27_nml_00[], pl27_nml_01[], pl27_nml_04[], pl27_nml_05[], pl27_nml_06[],
	pl27_nml_06_loop[], pl27_nml_07[], pl27_nml_08[], pl27_nml_09[], pl27_nml_09_loop[], pl27_nml_10[],
	pl27_nml_11[], pl27_nml_12[], pl27_nml_12_loop[], pl27_nml_13[], pl27_nml_14[], pl27_nml_15[],
	pl27_nml_15_loop[], pl27_nml_02[], pl27_nml_03[], pl27_nml_16[], pl27_nml_16_loop[], pl27_nml_17[],
	pl27_nml_17_loop[], pl27_nml_18[], pl27_nml_51[], pl27_nml_19[], pl27_nml_19_loop[], pl27_nml_20[],
	pl27_nml_20_loop[], pl27_nml_37[], pl27_nml_38[], pl27_nml_21[], pl27_nml_22[], pl27_nml_23[],
	pl27_nml_23_loop[], pl27_nml_24[], pl27_nml_25[], pl27_nml_26[], pl27_nml_26_loop[], pl27_nml_27[],
	pl27_nml_28[], pl27_nml_29[], pl27_nml_29_loop[], pl27_nml_64[], pl27_nml_65[], pl27_nml_66[],
	pl27_nml_30[], pl27_nml_30_loop[], pl27_nml_62[], pl27_nml_62_loop[], pl27_nml_32[], pl27_nml_34[],
	pl27_nml_54[], pl27_nml_55[], pl27_nml_56[], pl27_nml_33[], pl27_nml_35[], pl27_nml_36[], pl27_nml_80[],
	pl27_nml_81[], pl27_nml_82[], pl27_nml_83[], pl27_nml_39[], pl27_nml_39_loop[], pl27_nml_40[],
	pl27_nml_44[], pl27_nml_44_loop[], pl27_nml_45[], pl27_nml_42[], pl27_dm_00[], pl27_dm_01[],
	pl27_dm_01_loop[], pl27_dm_02[], pl27_dm_02_loop[], pl27_dm_03[], pl27_dm_03_loop[], pl27_dm_04[],
	pl27_dm_04_loop[], pl27_dm_05[], pl27_dm_05_loop[], pl27_dm_06[], pl27_dm_06_loop[], pl27_dm_07[],
	pl27_dm_07_loop[], pl27_dm_08[], pl27_dm_08_loop[], pl27_dm_09[], pl27_dm_09_loop[], pl27_dm_34[],
	pl27_dm_19[], pl27_dm_19_loop[], pl27_dm_20[], pl27_dm_20_loop[], pl27_dm_21[], pl27_dm_22[], pl27_dm_27[],
	pl27_dm_32[], pl27_dm_32_loop[], pl27_dm_33[], pl27_dm_33_loop[], pl27_nml_69[], pl27_nml_70[],
	pl27_nml_67[], pl27_nml_68[], pl27_nml_61[], pl27_nml_52[], pl27_dm_44[], pl27_dm_35[], pl27_dm_45[],
	pl27_dm_23[], pl27_dm_46[], pl27_dm_36[], pl27_dm_37[], pl27_dm_39[], pl27_dm_41[], pl27_dm_42[],
	pl27_dm_24[], pl27_dm_24_loop[], pl27_dm_26[], pl27_dm_25[], pl27_dm_25_loop[], pl27_dm_47[], pl27_dm_48[],
	pl27_own_01[], pl27_own_02[], pl27_own_03[], pl27_own_03_loop[], pl27_own_04[], pl27_own_04_loop[],
	pl27_own_05[], pl27_own_05_loop[], pl27_own_06[], pl27_own_09[], pl27_own_09_loop[], pl27_own_10[],
	pl27_own_11[], pl27_unused_00[], pl27_own_17[], pl27_own_18[], pl27_own_19[], pl27_own_15[],
	pl27_own_15_loop[], pl27_own_16[], pl27_own_12[], pl27_own_13[], pl27_own_14[], pl27_own_20[],
	pl27_own_20_loop[], pl27_own_21[], pl27_own_22[], pl27_own_23[], pl27_own_24[], pl27_own_25[],
	pl27_own_26[], pl27_own_27[], pl27_own_29[], pl27_own_31[], pl27_own_33[], pl27_own_35[],
	pl27_own_35_loop[], pl27_own_36[], pl27_own_38[], pl27_own_00[], pl27_own_37[], pl27_atck_00[],
	pl27_atck_01[], pl27_atck_02[], pl27_atck_04[], pl27_atck_05[], pl27_nml_71[], pl27_atck_06[],
	pl27_atck_08[], pl27_atck_10[], pl27_nml_72[], pl27_atck_11[], pl27_atck_12[], pl27_atck_13[],
	pl27_atck_14[], pl27_atck_15[], pl27_atck_16[], pl27_atck_17[], pl27_atck_18[], pl27_atck_19[],
	pl27_atck_20[], pl27_atck_21[], pl27_atck_22[], pl27_atck_23[], pl27_atck_30[], pl27_ef_00[], pl27_ef_01[],
	pl27_ef_02[], pl27_ef_03[], pl27_ef_03_loop[], pl27_ef_04[], pl27_ef_05[], pl27_ef_06[], pl27_ef_07[],
	pl27_ef_08[], pl27_shot_00[], pl27_shot_00_loop[], pl27_shot_01[], pl27_shot_02[], pl27_shot_03[],
	pl27_shot_10[], pl27_shot_07[], pl27_shot_11[], pl27_shot_11_loop[], pl27_shot_12[], pl27_shot_12_loop[],
	pl27_shot_13[], pl27_shot_13_loop[], pl27_shot_14[], pl27_shot_31[], pl27_shot_31_loop[], pl27_shot_32[],
	pl27_shot_32_loop[], pl27_shot_33[], pl27_shot_15[], pl27_shot_16[], pl27_shot_16_loop[], pl27_shot_17[],
	pl27_shot_17_loop[], pl27_shot_18[], pl27_shot_18_loop[], pl27_shot_19[], pl27_shot_20[], pl27_shot_08[],
	pl27_shot_09[], pl27_shot_04[], pl27_shot_45[], pl27_shot_45_loop[], pl27_shot_47[], pl27_shot_05[],
	pl27_shot_37[], pl27_shot_38[], pl27_shot_38_loop[], pl27_shot_46[], pl27_shot_40[], pl27_shot_21[],
	pl27_shot_21_loop[], pl27_shot_22[], pl27_shot_22_loop[], pl27_shot_23[], pl27_shot_23_loop[],
	pl27_shot_24[], pl27_shot_25[], pl27_shot_39[], pl27_shot_43[], pl27_shot_06[], pl27_shot_44[],
	pl27_shot_44_loop[], pl27_shot_26[], pl27_shot_26_loop[], pl27_shot_27[], pl27_shot_27_loop[],
	pl27_shot_28[], pl27_shot_28_loop[], pl27_shot_29[], pl27_shot_30[], pl27_shot_41[], pl27_shot_42[],
	pl27_shot_34[], pl27_shot_35[], pl27_shot_36[], pl27_unused_01[], pl27_shot_10_loop[];
extern const Sint32 *const pl27_unk_04[], *const pl27_nml_tbl[], *const pl27_own_tbl[], *const pl27_shot_tbl[],
	*const pl27_atck_tbl[], *const pl27_dm_tbl[], *const pl27_ef_tbl[];
extern const Sint32 *const *const pl27_grp_tbl[];
extern const void *const pl27_char_head[];

const void *const pl27_char_head[] = {
	pl27_grp_tbl, pl27_unk_04, pl27_shot_tbl, pl27_ef_tbl,
};

const Sint32 *const pl27_unk_04[] = {
	pl27_own_01, pl27_own_02, pl27_own_09, 0,
};

const Sint32 *const *const pl27_grp_tbl[] = {
	pl27_nml_tbl, pl27_dm_tbl, pl27_own_tbl, pl27_atck_tbl, pl27_nml_tbl, pl27_dm_tbl,
	pl27_own_tbl, pl27_atck_tbl, pl27_nml_tbl, pl27_dm_tbl, pl27_own_tbl, pl27_atck_tbl,
};

const Sint32 *const pl27_nml_tbl[] = {
	pl27_nml_00, pl27_nml_01, pl27_nml_02, pl27_nml_03, pl27_nml_04, pl27_nml_05,
	pl27_nml_06, pl27_nml_07, pl27_nml_08, pl27_nml_09, pl27_nml_10, pl27_nml_11,
	pl27_nml_12, pl27_nml_13, pl27_nml_14, pl27_nml_15, pl27_nml_16, pl27_nml_17,
	pl27_nml_18, pl27_nml_19, pl27_nml_20, pl27_nml_21, pl27_nml_22, pl27_nml_23,
	pl27_nml_24, pl27_nml_25, pl27_nml_26, pl27_nml_27, pl27_nml_28, pl27_nml_29,
	pl27_nml_30, pl27_nml_31, pl27_nml_32, pl27_nml_33, pl27_nml_34, pl27_nml_35,
	pl27_nml_36, pl27_nml_37, pl27_nml_38, pl27_nml_39, pl27_nml_40, pl27_nml_02,
	pl27_nml_42, pl27_nml_42, pl27_nml_44, pl27_nml_45, pl27_nml_44, pl27_nml_45,
	pl27_nml_44, pl27_nml_45, pl27_nml_31, pl27_nml_51, pl27_nml_52, pl27_nml_52,
	pl27_nml_54, pl27_nml_55, pl27_nml_56, pl27_nml_56, pl27_nml_31, pl27_nml_31,
	pl27_nml_00, pl27_nml_61, pl27_nml_62, pl27_nml_00, pl27_nml_64, pl27_nml_65,
	pl27_nml_66, pl27_nml_67, pl27_nml_68, pl27_nml_69, pl27_nml_70, pl27_nml_71,
	pl27_nml_72, pl27_nml_00, pl27_nml_00, pl27_nml_00, pl27_nml_00, pl27_nml_00,
	pl27_nml_00, pl27_nml_00, pl27_nml_80, pl27_nml_81, pl27_nml_82, pl27_nml_83,
	0,
};

const Sint32 *const pl27_own_tbl[] = {
	pl27_own_00, pl27_own_01, pl27_own_02, pl27_own_03, pl27_own_04, pl27_own_05,
	pl27_own_06, pl27_own_06, pl27_own_06, pl27_own_09, pl27_own_10, pl27_own_11,
	pl27_own_12, pl27_own_13, pl27_own_14, pl27_own_15, pl27_own_16, pl27_own_17,
	pl27_own_18, pl27_own_19, pl27_own_20, pl27_own_21, pl27_own_22, pl27_own_23,
	pl27_own_24, pl27_own_25, pl27_own_26, pl27_own_27, pl27_own_27, pl27_own_29,
	pl27_own_29, pl27_own_31, pl27_own_31, pl27_own_33, pl27_own_33, pl27_own_35,
	pl27_own_36, pl27_own_37, pl27_own_38,
};

const Sint32 *const pl27_shot_tbl[] = {
	pl27_shot_00, pl27_shot_01, pl27_shot_02, pl27_shot_03, pl27_shot_04, pl27_shot_05,
	pl27_shot_06, pl27_shot_07, pl27_shot_08, pl27_shot_09, pl27_shot_10, pl27_shot_11,
	pl27_shot_12, pl27_shot_13, pl27_shot_14, pl27_shot_15, pl27_shot_16, pl27_shot_17,
	pl27_shot_18, pl27_shot_19, pl27_shot_20, pl27_shot_21, pl27_shot_22, pl27_shot_23,
	pl27_shot_24, pl27_shot_25, pl27_shot_26, pl27_shot_27, pl27_shot_28, pl27_shot_29,
	pl27_shot_30, pl27_shot_31, pl27_shot_32, pl27_shot_33, pl27_shot_34, pl27_shot_35,
	pl27_shot_36, pl27_shot_37, pl27_shot_38, pl27_shot_39, pl27_shot_40, pl27_shot_41,
	pl27_shot_42, pl27_shot_43, pl27_shot_44, pl27_shot_45, pl27_shot_46, pl27_shot_47,
	0,
};

const Sint32 *const pl27_atck_tbl[] = {
	pl27_atck_00, pl27_atck_01, pl27_atck_02, pl27_atck_02, pl27_atck_04, pl27_atck_05,
	pl27_atck_06, pl27_atck_06, pl27_atck_08, pl27_atck_08, pl27_atck_10, pl27_atck_11,
	pl27_atck_12, pl27_atck_13, pl27_atck_14, pl27_atck_15, pl27_atck_16, pl27_atck_17,
	pl27_atck_18, pl27_atck_19, pl27_atck_20, pl27_atck_21, pl27_atck_22, pl27_atck_23,
	pl27_atck_18, pl27_atck_19, pl27_atck_20, pl27_atck_21, pl27_atck_22, pl27_atck_23,
	pl27_atck_30, pl27_nml_00, 0,
};

const Sint32 *const pl27_dm_tbl[] = {
	pl27_dm_00, pl27_dm_01, pl27_dm_02, pl27_dm_03, pl27_dm_04, pl27_dm_05,
	pl27_dm_06, pl27_dm_07, pl27_dm_08, pl27_dm_09, pl27_nml_21, pl27_nml_22,
	pl27_nml_23, pl27_nml_24, pl27_nml_25, pl27_nml_26, pl27_nml_27, pl27_nml_28,
	pl27_nml_29, pl27_dm_19, pl27_dm_20, pl27_dm_21, pl27_dm_22, pl27_dm_23,
	pl27_dm_24, pl27_dm_25, pl27_dm_26, pl27_dm_27, pl27_dm_19, pl27_dm_21,
	pl27_nml_30, pl27_nml_31, pl27_dm_32, pl27_dm_33, pl27_dm_34, pl27_dm_35,
	pl27_dm_36, pl27_dm_37, pl27_dm_37, pl27_dm_39, pl27_dm_39, pl27_dm_41,
	pl27_dm_42, pl27_nml_52, pl27_dm_44, pl27_dm_45, pl27_dm_46, pl27_dm_47,
	pl27_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 31: pl_dm51 */
const Sint32 pl27_nml_31[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,       88,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 0: pl27_win0, pl27_appear2, pl27_appear3, pl27_appear5, vs15_appear2, vs23_appear2, pl_init,
   pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set
   (63 + no) */
const Sint32 pl27_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    35,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    37,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl27_nml_01[] = {
	CG_FRAME(    14,          0,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,    42,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl27_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl27_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl27_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl27_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    78,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    79,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl27_nml_02[] = {
	CG_FRAME(     8,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    48,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl27_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl27_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl27_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl27_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl27_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl27_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl27_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl27_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,    43, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    44,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    46,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    47,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    48, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    50,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    51,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    52,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl27_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,    93,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    83,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl27_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl27_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl27_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl27_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl27_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    87,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl27_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl27_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   182,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl27_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   181,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_29_loop ),
};

const Sint32 pl27_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   180,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   179,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   182,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   181,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl27_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   113,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   114,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   115,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   116,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   117,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   118,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   119,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_30_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_30_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl27_nml_62[] = {
	CG_FRAME(     4,          0,    0,    1,   116,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   112,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl27_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    88,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    89,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    90,     -1,  15,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl27_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl27_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl27_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl27_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl27_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl27_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 36: pl27_appear0 */
const Sint32 pl27_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    1,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 80: vs15_appear0 */
const Sint32 pl27_nml_80[] = {
	CG_FRAME(     8,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   170, 0xf003,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 81: pl27_appear0 */
const Sint32 pl27_nml_81[] = {
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     7,          0,    0,    0,    35,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     8,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     8,          0,    0,    0,    37,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     7,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_NEXT( pl27_nml_81 ),
};

/* nml 82: pl27_appear4 */
const Sint32 pl27_nml_82[] = {
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   348, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 83: vs23_appear0 */
const Sint32 pl27_nml_83[] = {
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    1,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl27_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl27_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

const Sint32 pl27_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   152, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    15 ),
	CG_FRAME(     4,          0,    0,    0,   155, 0xf007,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    15 ),
};

const Sint32 pl27_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    15 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    15 ),
	CG_NEXT( pl27_nml_44_loop ),
};

const Sint32 pl27_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   158, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(   102,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(    12,  FRAME_END,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl27_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
};

const Sint32 pl27_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   420,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   421,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   422,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   422,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_00 ),
};

const Sint32 pl27_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl27_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_01_loop ),
};

const Sint32 pl27_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl27_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl27_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   399,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   398,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl27_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_03_loop ),
};

const Sint32 pl27_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl27_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   400,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl27_dm_04_loop ),
};

const Sint32 pl27_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl27_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   400,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl27_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl27_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   402,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   403,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl27_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   400,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl27_dm_06_loop ),
};

const Sint32 pl27_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   405,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl27_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl27_dm_07_loop ),
};

const Sint32 pl27_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl27_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl27_dm_08_loop ),
};

const Sint32 pl27_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   408,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   407,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl27_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl27_dm_09_loop ),
};

const Sint32 pl27_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   403,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl27_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   414,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl27_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   415,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl27_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl27_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl27_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   418,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl27_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl27_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   420,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl27_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   421,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl27_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   422,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,    12 ),
	CG_NEXT( pl27_dm_27 ),
};

const Sint32 pl27_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   404,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   404,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_32_loop ),
};

const Sint32 pl27_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   402,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl27_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   416,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl27_dm_33_loop ),
};

/* nml 69: max_start_set */
const Sint32 pl27_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl27_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl27_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   111,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   111,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl27_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   183,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   183,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   183,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl27_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   184,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   186,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl27_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   2,    0,  22,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl27_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   129,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   130,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl27_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   412,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

const Sint32 pl27_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   409,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   420,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   421,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl27_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   413,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl27_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   414,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl27_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   415,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl27_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   416,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl27_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   417,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl27_dm_42 ),
};

const Sint32 pl27_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   414,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl27_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    11 ),
	CG_FRAME(    12,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    11 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    11 ),
	CG_NEXT( pl27_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl27_dm_25[] = {
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    83,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    34,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl27_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   441,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   443,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   445, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   446,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   448,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   451,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   453,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   454,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   455,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    83,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 48: pl_dm01 */
const Sint32 pl27_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   441,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   443,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   445, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   446,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   448,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   455,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
};

/* own 1: pl27_nage0 */
const Sint32 pl27_own_01[] = {
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     7 ),
	CG_FRAME(     3,          0,    0,    0,   359, 0x3028,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
};

/* own 2: pl27_nage0 */
const Sint32 pl27_own_02[] = {
	CG_FRAME(     6,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,    10 ),
	CG_FRAME(    10,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   385, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

/* own 3: pl27_sp00 (3 + atck_level) */
const Sint32 pl27_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,    72, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_03_loop[] = {
	CG_FRAME(     8,          0,   -1,    1,   316, 0x1025,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   317,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   318,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,   -1,    0,   319,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_own_03_loop ),
};

const Sint32 pl27_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,    72, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_04_loop[] = {
	CG_FRAME(     8,          0,   -1,    1,   316, 0x1025,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   317,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   318,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,   -1,    0,   319,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_own_04_loop ),
};

const Sint32 pl27_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,    72, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_05_loop[] = {
	CG_FRAME(     8,          0,   -1,    1,   316, 0x1025,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   317,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,    0,   318,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,   -1,    0,   319,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_own_05_loop ),
};

/* own 6: pl27_sp02 (6 + atck_level) */
const Sint32 pl27_own_06[] = {
	CG_FRAME(    24,          0,    0,    0,    93,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    72,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: pl27_sp21 */
const Sint32 pl27_own_09[] = {
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,    14 ),
};

const Sint32 pl27_own_09_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   322,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    13,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    14,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   324, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,    14 ),
	CG_FRAME(     8,          0,    0,    1,   325,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,    14 ),
	CG_FRAME(     6,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   328, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,    14 ),
	CG_FRAME(     8,          0,    0,    2,   329,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,    14 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,    14 ),
	CG_NEXT( pl27_own_09_loop ),
};

/* own 10: pl27_sp22 */
const Sint32 pl27_own_10[] = {
	CG_FRAME(     8,          0,    0,    1,   328,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,    14 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 11: pl27_sp20 */
const Sint32 pl27_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   348,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 17: pl27_sp40 */
const Sint32 pl27_own_17[] = {
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(    22,          0,    0,    0,   348, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl27_sp50 */
const Sint32 pl27_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(    22,          0,    0,    0,   348, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 19: pl27_sp30 */
const Sint32 pl27_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     5 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     5 ),
	CG_FRAME(    22,          0,    0,    0,   348, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     5 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl27_sp70 */
const Sint32 pl27_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     6 ),
	CG_FRAME(    50,          0,    0,    1,   352, 0x3013,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   352, 0xf003,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   353,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   355,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_own_15_loop ),
};

/* own 16: pl27_sp73 */
const Sint32 pl27_own_16[] = {
	CG_FRAME(    10,          0,    0,    0,   353,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   352,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl27_sp10 (12 + atck_level) */
const Sint32 pl27_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   331, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   334,     -1,  58,    0,   0,     0,   0,     4,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   337, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   338,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  56,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   331, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   334,     -1,  58,    0,   0,     0,   0,     4,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   337, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   338,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  56,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_14[] = {
	CG_FRAME(     2,          0,    0,    0,   331, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   334,     -1,  58,    0,   0,     0,   0,     4,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   337, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   338,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  56,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 20: pl27_sp60 */
const Sint32 pl27_own_20[] = {
	CG_FRAME(     3,          0,    0,    0,   111, 0x301b,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   111,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_own_20_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    43, 0x1436,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48, 0x1437,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    52,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_own_20_loop ),
};

/* own 21: pl27_sp63 */
const Sint32 pl27_own_21[] = {
	CG_FRAME(     1,          0,    0,    0,   349, 0x143e,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   349, 0x300e,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   349,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 22: pl27_sp64 */
const Sint32 pl27_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   350, 0x1432,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   351,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   294,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   296,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 23: pl27_sp68 */
const Sint32 pl27_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   350, 0x1434,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   351,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   294,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   296,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 24: pl27_sp63 (24 + atck_level) */
const Sint32 pl27_own_24[] = {
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   45,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   45,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   206, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   1,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   202, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   217, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   218, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   221,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   222,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   223,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   224,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   225,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   226,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   227,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,   50,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     3,          0,    0,    0,   232,     -1,   1,   50,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     3,          0,    0,    0,   233,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    1,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
};

const Sint32 pl27_own_25[] = {
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   59,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   59,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   59,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   205, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   206, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   59,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,   1,   63,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,   1,   63,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   218, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   222,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,    72, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    1,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
};

const Sint32 pl27_own_26[] = {
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   66,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   66,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   66,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   205, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   206, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   1,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,   66,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228, 0x300b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   229,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,   1,   70,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,   1,   70,   4,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   218, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,   71,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   222,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,    72, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    1,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   316, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   317,     -1,   1,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,   -1,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
};

/* own 27: pl27_sp66 (27 + atck_level) */
const Sint32 pl27_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     6,          0,    0,    0,   291, 0x300c,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    1,   292, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   293, 0x1022,   2,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   293,     -1,   2,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     6,          0,    0,    0,   295,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 29: pl27_sp66 (29 + atck_level) */
const Sint32 pl27_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,   349, 0x301c,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     1,          0,    0,    0,   349, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   349,     -1,   3,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl27_sp66 (31 + atck_level) */
const Sint32 pl27_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   202, 0x3009,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl27_sp66 (33 + atck_level) */
const Sint32 pl27_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   112, 0x301d,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   113, 0x1025,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   114,     -1,   2,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   115,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   116,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     4,          0,    0,    1,   117,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     5,          0,    0,    0,   120,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 35: pl27_sp66 */
const Sint32 pl27_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
};

const Sint32 pl27_own_35_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   322,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   325,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   329,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_NEXT( pl27_own_35_loop ),
};

/* own 36: pl27_sp6b */
const Sint32 pl27_own_36[] = {
	CG_FRAME(     8,          0,    0,    1,   328,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     9 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 38: pl27_sp66 */
const Sint32 pl27_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: vs23_appear3, pl27_sp80 */
const Sint32 pl27_own_00[] = {
	CG_FRAME(     4,          0,    0,    0,   132, 0x3010,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   132,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 37: pl27_sp90 */
const Sint32 pl27_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291, 0x300c,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   292, 0x1430,  10,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   293, 0x1022,   2,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   293,     -1,   2,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   295,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_00[] = {
	CG_FRAME(     4,          0,    0,    0,   187, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,  32,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_01[] = {
	CG_FRAME(     4,          0,    0,    0,   211, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,  33,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299, 0x1221,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   302,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    1,   300,     -1,  34,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   301,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   302,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   194, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,  35,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,  35,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   198,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_05[] = {
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   218, 0x1322,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,  36,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   221,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   222,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl27_nml_71[] = {
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   218, 0x1322,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,  36,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   221,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   222,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_06[] = {
	CG_FRAME(     4,          0,    0,    0,   202, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,  37,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_08[] = {
	CG_FRAME(     6,          0,    0,    0,   304, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   305,     -1,  38,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   306,     -1,  38,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   307,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_10[] = {
	CG_FRAME(     6,          9,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,  37,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   208,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl27_nml_72[] = {
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,  37,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   208,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_11[] = {
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1325,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  39,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  39,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   233,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   234,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   236, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  41,   13,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   238,     -1,  41,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   239,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   240,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_13[] = {
	CG_FRAME(     6,          0,    0,    0,   311, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   312,     -1,  42,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   313,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_14[] = {
	CG_FRAME(     2,          9,    0,    0,   241,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   243, 0x1322,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,  43,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,  44,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_15[] = {
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   253, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254,     -1,  45,   14,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  45,   14,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   253, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254,     -1,  45,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  45,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260, 0x1325,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  46,   18,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,  46,   18,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   263,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   264,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   281, 0x1120,  47,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  48,   19,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   283,     -1,  48,   19,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   284,     -1,  49,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   281, 0x1221,  47,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  49,   21,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,  49,   21,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   284,     -1,  49,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   268,     -1,  47,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   269,     -1,  47,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  47,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271, 0x1322,  50,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,  50,   23,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  50,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,  47,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   275,     -1,  47,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_21[] = {
	CG_FRAME(     3,          0,    0,    0,   276,     -1,  47,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277, 0x1123,  47,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  51,   20,   4,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  51,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  51,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  51,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,  51,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  52,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   276,     -1,  47,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_22[] = {
	CG_FRAME(     4,          0,    0,    0,   276,     -1,  47,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277, 0x1224,  47,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   278,     -1,  52,   22,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  52,   22,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  52,   22,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  52,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   276,     -1,  47,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_23[] = {
	CG_FRAME(     6,          0,    0,    0,   285, 0x1325,  47,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,  53,   24,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,  53,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   289,     -1,  47,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_nml_51 ),
};

const Sint32 pl27_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   291, 0x300c,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   292, 0x1430,  54,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   293, 0x1022,  54,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   293,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   295,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl27_ef_tbl[] = {
	pl27_ef_00, pl27_ef_01, pl27_ef_02, pl27_ef_03, pl27_ef_04, pl27_ef_05,
	pl27_ef_06, pl27_ef_07, pl27_ef_08, 0,
};

const Sint32 pl27_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl27_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1 ),
};

const Sint32 pl27_ef_02[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    25,     -1 ),
	CG_NEXT( pl27_ef_02 ),
};

const Sint32 pl27_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    1,    -1,     -1 ),
};

const Sint32 pl27_ef_03_loop[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    33,     -1 ),
	CG_NEXT( pl27_ef_03_loop ),
};

const Sint32 pl27_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl27_ef_05[] = {
	CG_EF_FRAME(     1,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl27_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl27_ef_07[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl27_ef_08[] = {
	CG_FRAME(     6,          0,    0,    0,    -1,     -1,   2,    0,   0,     0,   0,     0,  -1,      255,     2,      0,    0,     0 ),
	CG_FRAME(     1,          0,   -1,   -1,     2, 0x0000,   2,    0, 255,    -1,   2,     0,   0,        0,     3,      0,  255,   255 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   2,    0,   0,     0,   5,     0,  -1,      255,     2,      0,    0,     0 ),
	0xffff0006,
	0x00004002,
	0xffffffff,
};

const Sint32 pl27_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_00_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   463,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   464,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_00_loop ),
};

const Sint32 pl27_shot_01[] = {
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   470,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   476,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_01 ),
};

const Sint32 pl27_shot_02[] = {
	CG_FRAME(     6,          0,    0,    0,   476,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   470,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   465,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_02 ),
};

const Sint32 pl27_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

#ifdef CVS2_REV2
const Sint32 pl27_shot_07[] = {
	CG_FRAME(     3,          0,    0,    0,   482,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484, 0x1436,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   487, 0x1437,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_07 ),
};

#endif
const Sint32 pl27_shot_10[] = {
	CG_FRAME(     2,          0,    0,    1,   480, 0x301f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

#ifdef CVS2_REV2
const Sint32 pl27_shot_10_loop[] = {
#else
const Sint32 pl27_shot_07[] = {
#endif
	CG_FRAME(     3,          0,    0,    0,   482,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   487, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_NEXT( pl27_shot_10_loop ),
#else
	CG_NEXT( pl27_shot_07 ),
#endif
};

const Sint32 pl27_shot_11[] = {
	CG_FRAME(     2,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490, 0x3029,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491, 0x143c,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_11_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_11_loop ),
};

const Sint32 pl27_shot_12[] = {
	CG_FRAME(     2,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490, 0x3029,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491, 0x143c,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_12_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_12_loop ),
};

const Sint32 pl27_shot_13[] = {
	CG_FRAME(     2,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490, 0x3029,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491, 0x143c,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_13_loop ),
};

const Sint32 pl27_shot_14[] = {
	CG_FRAME(     4,          0,    0,    0,   481, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_31[] = {
	CG_FRAME(     2,          0,    0,    1,   480, 0x301f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_31_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   482,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   487, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_31_loop ),
};

const Sint32 pl27_shot_32[] = {
	CG_FRAME(     2,          0,    0,    1,   488,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490, 0x3029,   1,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491, 0x143c,   1,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_32_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_32_loop ),
};

const Sint32 pl27_shot_33[] = {
	CG_FRAME(     4,          0,    0,    0,   481, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_15[] = {
	CG_FRAME(     4,          0,    0,    1,   496, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   498,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_16[] = {
	CG_FRAME(     2,          0,    0,    1,   499, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   500, 0x3020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500, 0x1054,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_16_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   501, 0x3029,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   504,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_16_loop ),
};

const Sint32 pl27_shot_17[] = {
	CG_FRAME(     2,          0,    0,    1,   499, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   500, 0x3020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500, 0x1054,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_17_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   501, 0x3029,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   504,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_17_loop ),
};

const Sint32 pl27_shot_18[] = {
	CG_FRAME(     2,          0,    0,    1,   499, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   500, 0x3020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   500, 0x1054,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_18_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   501, 0x3029,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   504,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_18_loop ),
};

const Sint32 pl27_shot_19[] = {
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_20[] = {
	CG_FRAME(     6,          0,    0,    0,   496, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_08[] = {
	CG_FRAME(     4,          0,    0,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   518,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_09[] = {
	CG_FRAME(     4,          0,    0,    0,   519, 0x1440,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   520,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_04[] = {
	CG_FRAME(     4,          0,    0,    0,   540, 0x3014,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   544,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   545,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_45[] = {
	CG_FRAME(     4,          0,    0,    0,   540, 0x3014,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_45_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   543,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_45_loop ),
};

const Sint32 pl27_shot_47[] = {
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   167,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_05[] = {
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_00 ),
};

const Sint32 pl27_shot_37[] = {
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_00 ),
};

const Sint32 pl27_shot_38[] = {
	CG_FRAME(     1,          0,    0,    1,   530,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   533,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   534, 0x301e,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   535,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_38_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   530,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   531,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   532,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   533,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   534,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   535,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_38_loop ),
};

const Sint32 pl27_shot_46[] = {
	CG_FRAME(    32,          0,    0,    0,   552,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   554, 0x3022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_00 ),
};

const Sint32 pl27_shot_40[] = {
	CG_FRAME(     8,          0,    0,    0,   557,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   558,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   559,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   560,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   561,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   562,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   563,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   564,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   565,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_00 ),
};

const Sint32 pl27_shot_21[] = {
	CG_FRAME(     1,          0,    0,    0,   479, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_21_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   506, 0x3029,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   507,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   508,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   509,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   510,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   511,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   512,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    1,   513,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_21_loop ),
};

const Sint32 pl27_shot_22[] = {
	CG_FRAME(     3,          0,    0,    0,   479, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_22_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   506, 0x3029,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   507,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   508,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   509,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   510,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   511,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   512,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    1,   513,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_22_loop ),
};

const Sint32 pl27_shot_23[] = {
	CG_FRAME(     5,          0,    0,    0,   479, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_23_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   506, 0x3029,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   507,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   508,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   509,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   510,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   511,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   512,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    1,   513,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_23_loop ),
};

const Sint32 pl27_shot_24[] = {
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_24 ),
};

const Sint32 pl27_shot_25[] = {
	CG_FRAME(     6,          0,    0,    0,   479, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_39[] = {
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   566,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_43[] = {
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   524,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_06[] = {
	CG_FRAME(     4,          0,    0,    0,   525, 0x3014,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   526,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   526,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   526,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   526,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_44[] = {
	CG_FRAME(     4,          0,    0,    0,   525, 0x3014,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_44_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   526,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   527,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_44_loop ),
};

const Sint32 pl27_shot_26[] = {
	CG_FRAME(     8,          0,    1,    1,   528, 0x3022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   529, 0x3021,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_26_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_26_loop ),
};

const Sint32 pl27_shot_27[] = {
	CG_FRAME(     8,          0,    1,    1,   528, 0x3022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   529, 0x3021,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_27_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_27_loop ),
};

const Sint32 pl27_shot_28[] = {
	CG_FRAME(     8,          0,    1,    1,   528, 0x3022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   529, 0x3021,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_28_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   530,     -1,   1,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   531,     -1,   1,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   532,     -1,   1,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   533,     -1,   1,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   534,     -1,   1,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   535,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_28_loop ),
};

const Sint32 pl27_shot_29[] = {
	CG_FRAME(     8,          0,    0,    0,   536,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   537,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   537,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_30[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   539,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   539,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl27_shot_41[] = {
	CG_FRAME(    18,          0,    0,    0,   389,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389, 0x3022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389, 0x3029,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   390,     -1,   0,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   391,     -1,   0,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   392,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   458,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_42[] = {
	CG_FRAME(     8,          0,    0,    0,   434,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   435,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl27_shot_42 ),
};

const Sint32 pl27_shot_34[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_35[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1,   2,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_shot_36[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl27_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

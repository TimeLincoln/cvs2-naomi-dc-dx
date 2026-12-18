/* Mai Shiranui (fighter 20): the animations, PL14_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl14_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl14_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl14.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl14_GROUP_tbl     a group's animations
   pl14_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl14_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl14_shot_NN, pl14_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl14_unused_NN     frames that nothing reaches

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

extern const Sint32 pl14_nml_00[], pl14_nml_01[], pl14_nml_02[], pl14_nml_03[], pl14_nml_04[], pl14_nml_05[],
	pl14_nml_06[], pl14_nml_06_loop[], pl14_nml_07[], pl14_nml_08[], pl14_nml_09[], pl14_nml_09_loop[],
	pl14_nml_10[], pl14_nml_11[], pl14_nml_12[], pl14_nml_12_loop[], pl14_nml_13[], pl14_nml_14[],
	pl14_nml_15[], pl14_nml_15_loop[], pl14_nml_16[], pl14_nml_16_loop[], pl14_nml_17[], pl14_nml_17_loop[],
	pl14_nml_18[], pl14_nml_51[], pl14_nml_19[], pl14_nml_19_loop[], pl14_nml_20[], pl14_nml_20_loop[],
	pl14_nml_30[], pl14_nml_30_loop[], pl14_nml_67[], pl14_nml_68[], pl14_nml_69[], pl14_nml_69_loop[],
	pl14_nml_70[], pl14_nml_31[], pl14_nml_31_loop[], pl14_nml_62[], pl14_nml_62_loop[], pl14_nml_32[],
	pl14_nml_34[], pl14_nml_36[], pl14_nml_80[], pl14_nml_81[], pl14_nml_42[], pl14_nml_44[], pl14_nml_45[],
	pl14_nml_47[], pl14_nml_37[], pl14_nml_38[], pl14_nml_33[], pl14_nml_35[], pl14_nml_60[], pl14_nml_21[],
	pl14_nml_22[], pl14_nml_23[], pl14_nml_23_loop[], pl14_nml_24[], pl14_nml_25[], pl14_nml_26[],
	pl14_nml_26_loop[], pl14_nml_27[], pl14_nml_28[], pl14_nml_29[], pl14_nml_29_loop[], pl14_nml_64[],
	pl14_nml_65[], pl14_nml_66[], pl14_nml_39[], pl14_nml_39_loop[], pl14_nml_40[], pl14_dm_00[], pl14_dm_01[],
	pl14_dm_01_loop[], pl14_dm_02[], pl14_dm_02_loop[], pl14_dm_03[], pl14_dm_03_loop[], pl14_dm_04[],
	pl14_dm_04_loop[], pl14_dm_05[], pl14_dm_05_loop[], pl14_dm_06[], pl14_dm_06_loop[], pl14_dm_07[],
	pl14_dm_07_loop[], pl14_dm_08[], pl14_dm_08_loop[], pl14_dm_09[], pl14_dm_09_loop[], pl14_dm_34[],
	pl14_dm_19[], pl14_dm_19_loop[], pl14_dm_20[], pl14_dm_21[], pl14_dm_22[], pl14_dm_27[], pl14_dm_32[],
	pl14_dm_32_loop[], pl14_dm_33[], pl14_dm_33_loop[], pl14_nml_61[], pl14_nml_52[], pl14_dm_44[],
	pl14_dm_35[], pl14_dm_45[], pl14_dm_45_loop[], pl14_dm_23[], pl14_dm_23_loop[], pl14_dm_46[], pl14_dm_36[],
	pl14_dm_37[], pl14_dm_39[], pl14_dm_41[], pl14_dm_42[], pl14_dm_24[], pl14_dm_24_loop[], pl14_dm_26[],
	pl14_dm_25[], pl14_dm_25_loop[], pl14_dm_47[], pl14_dm_47_loop[], pl14_dm_48[], pl14_dm_48_loop[],
	pl14_own_00[], pl14_own_00_loop[], pl14_unused_00[], pl14_own_44[], pl14_own_44_loop[], pl14_own_45[],
	pl14_own_45_loop[], pl14_own_46[], pl14_own_46_loop[], pl14_own_47[], pl14_own_43[], pl14_own_37[],
	pl14_own_40[], pl14_unused_01[], pl14_own_22[], pl14_own_25[], pl14_own_25_loop[], pl14_own_26[],
	pl14_own_26_loop[], pl14_own_27[], pl14_own_27_loop[], pl14_own_28[], pl14_own_28_loop[], pl14_own_48[],
	pl14_own_49[], pl14_own_49_loop[], pl14_own_50[], pl14_own_50_loop[], pl14_own_51[], pl14_own_51_loop[],
	pl14_own_52[], pl14_own_52_loop[], pl14_own_03[], pl14_own_07[], pl14_own_07_loop[], pl14_own_08[],
	pl14_own_08_loop[], pl14_own_09[], pl14_own_09_loop[], pl14_own_31[], pl14_own_31_loop[], pl14_own_32[],
	pl14_own_32_loop[], pl14_own_33[], pl14_own_33_loop[], pl14_own_34[], pl14_own_35[], pl14_own_36[],
	pl14_nml_71[], pl14_nml_72[], pl14_own_53[], pl14_own_53_loop[], pl14_nml_54[], pl14_nml_55[],
	pl14_nml_56[], pl14_own_54[], pl14_own_54_loop[], pl14_nml_58[], pl14_nml_58_loop[], pl14_own_55[],
	pl14_own_56[], pl14_own_04[], pl14_own_04_loop[], pl14_own_05[], pl14_own_05_loop[], pl14_own_06[],
	pl14_own_06_loop[], pl14_own_10[], pl14_own_10_loop[], pl14_own_11[], pl14_own_11_loop[], pl14_own_12[],
	pl14_own_12_loop[], pl14_own_13[], pl14_own_13_loop[], pl14_own_16[], pl14_own_16_loop[], pl14_own_17[],
	pl14_own_17_loop[], pl14_own_19[], pl14_own_18[], pl14_own_18_loop[], pl14_own_21[], pl14_atck_00[],
	pl14_atck_01[], pl14_atck_02[], pl14_atck_04[], pl14_atck_05[], pl14_atck_06[], pl14_atck_07[],
	pl14_atck_08[], pl14_atck_09[], pl14_atck_10[], pl14_atck_11[], pl14_atck_12[], pl14_atck_13[],
	pl14_atck_14[], pl14_atck_15[], pl14_atck_16[], pl14_atck_16_loop[], pl14_atck_30[], pl14_atck_17[],
	pl14_atck_18[], pl14_atck_24[], pl14_atck_19[], pl14_atck_25[], pl14_atck_20[], pl14_atck_26[],
	pl14_atck_21[], pl14_atck_27[], pl14_atck_22[], pl14_atck_28[], pl14_atck_23[], pl14_shot_00[],
	pl14_shot_00_loop[], pl14_shot_01[], pl14_shot_01_loop[], pl14_shot_02[], pl14_shot_02_loop[],
	pl14_shot_03[], pl14_shot_04[], pl14_shot_07[], pl14_shot_07_loop[], pl14_shot_08[], pl14_shot_08_loop[],
	pl14_shot_09[], pl14_shot_09_loop[], pl14_shot_10[], pl14_shot_10_loop[], pl14_shot_11[],
	pl14_shot_11_loop[], pl14_shot_12[], pl14_shot_12_loop[], pl14_shot_13[], pl14_shot_15[], pl14_ef_23[],
	pl14_ef_25[], pl14_ef_28[], pl14_ef_27[], pl14_ef_30[], pl14_ef_01[], pl14_ef_02[], pl14_ef_03[],
	pl14_ef_04[], pl14_ef_05[], pl14_ef_06[], pl14_ef_07[], pl14_ef_00[], pl14_ef_09[], pl14_ef_10[],
	pl14_ef_11[], pl14_ef_12[], pl14_ef_13[], pl14_ef_14[], pl14_ef_15[], pl14_ef_16[], pl14_ef_17[],
	pl14_ef_18[], pl14_ef_19[], pl14_ef_20[], pl14_ef_20_loop[], pl14_ef_21[], pl14_ef_22[];
extern const Sint32 *const pl14_unk_04[], *const pl14_nml_tbl[], *const pl14_own_tbl[], *const pl14_atck_tbl[],
	*const pl14_dm_tbl[], *const pl14_shot_tbl[], *const pl14_ef_tbl[];
extern const Sint32 *const *const pl14_grp_tbl[];
extern const void *const pl14_char_head[];

const void *const pl14_char_head[] = {
	pl14_grp_tbl, pl14_unk_04, pl14_shot_tbl, pl14_ef_tbl,
};

const Sint32 *const pl14_unk_04[] = {
	pl14_own_53, pl14_own_54, pl14_nml_58, pl14_own_55, 0,
};

const Sint32 *const *const pl14_grp_tbl[] = {
	pl14_nml_tbl, pl14_dm_tbl, pl14_own_tbl, pl14_atck_tbl, pl14_nml_tbl, pl14_dm_tbl,
	pl14_own_tbl, pl14_atck_tbl, pl14_nml_tbl, pl14_dm_tbl, pl14_own_tbl, pl14_atck_tbl,
};

const Sint32 *const pl14_nml_tbl[] = {
	pl14_nml_00, pl14_nml_01, pl14_nml_02, pl14_nml_03, pl14_nml_04, pl14_nml_05,
	pl14_nml_06, pl14_nml_07, pl14_nml_08, pl14_nml_09, pl14_nml_10, pl14_nml_11,
	pl14_nml_12, pl14_nml_13, pl14_nml_14, pl14_nml_15, pl14_nml_16, pl14_nml_17,
	pl14_nml_18, pl14_nml_19, pl14_nml_20, pl14_nml_21, pl14_nml_22, pl14_nml_23,
	pl14_nml_24, pl14_nml_25, pl14_nml_26, pl14_nml_27, pl14_nml_28, pl14_nml_29,
	pl14_nml_30, pl14_nml_31, pl14_nml_32, pl14_nml_33, pl14_nml_34, pl14_nml_35,
	pl14_nml_36, pl14_nml_37, pl14_nml_38, pl14_nml_39, pl14_nml_40, pl14_nml_02,
	pl14_nml_42, pl14_nml_42, pl14_nml_44, pl14_nml_45, pl14_nml_44, pl14_nml_47,
	pl14_nml_44, pl14_nml_45, pl14_nml_00, pl14_nml_51, pl14_nml_52, pl14_nml_52,
	pl14_nml_54, pl14_nml_55, pl14_nml_56, pl14_nml_56, pl14_nml_58, pl14_nml_58,
	pl14_nml_60, pl14_nml_61, pl14_nml_62, pl14_nml_00, pl14_nml_64, pl14_nml_65,
	pl14_nml_66, pl14_nml_67, pl14_nml_68, pl14_nml_69, pl14_nml_70, pl14_nml_71,
	pl14_nml_72, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00,
	pl14_nml_00, pl14_nml_00, pl14_nml_80, pl14_nml_81, 0,
};

const Sint32 *const pl14_own_tbl[] = {
	pl14_own_00, pl14_own_00, pl14_own_00, pl14_own_03, pl14_own_04, pl14_own_05,
	pl14_own_06, pl14_own_07, pl14_own_08, pl14_own_09, pl14_own_10, pl14_own_11,
	pl14_own_12, pl14_own_13, pl14_own_13, pl14_own_13, pl14_own_16, pl14_own_17,
	pl14_own_18, pl14_own_19, pl14_own_19, pl14_own_21, pl14_own_22, pl14_own_22,
	pl14_own_22, pl14_own_25, pl14_own_26, pl14_own_27, pl14_own_28, pl14_own_28,
	pl14_own_28, pl14_own_31, pl14_own_32, pl14_own_33, pl14_own_34, pl14_own_35,
	pl14_own_36, pl14_own_37, pl14_own_37, pl14_own_37, pl14_own_40, pl14_own_40,
	pl14_own_40, pl14_own_43, pl14_own_44, pl14_own_45, pl14_own_46, pl14_own_47,
	pl14_own_48, pl14_own_49, pl14_own_50, pl14_own_51, pl14_own_52, pl14_own_53,
	pl14_own_54, pl14_own_55, pl14_own_56, 0,
};

const Sint32 *const pl14_atck_tbl[] = {
	pl14_atck_00, pl14_atck_01, pl14_atck_02, pl14_atck_02, pl14_atck_04, pl14_atck_05,
	pl14_atck_06, pl14_atck_07, pl14_atck_08, pl14_atck_09, pl14_atck_10, pl14_atck_11,
	pl14_atck_12, pl14_atck_13, pl14_atck_14, pl14_atck_15, pl14_atck_16, pl14_atck_17,
	pl14_atck_18, pl14_atck_19, pl14_atck_20, pl14_atck_21, pl14_atck_22, pl14_atck_23,
	pl14_atck_24, pl14_atck_25, pl14_atck_26, pl14_atck_27, pl14_atck_28, pl14_atck_23,
	pl14_atck_30, 0,
};

const Sint32 *const pl14_dm_tbl[] = {
	pl14_dm_00, pl14_dm_01, pl14_dm_02, pl14_dm_03, pl14_dm_04, pl14_dm_05,
	pl14_dm_06, pl14_dm_07, pl14_dm_08, pl14_dm_09, pl14_nml_21, pl14_nml_22,
	pl14_nml_23, pl14_nml_24, pl14_nml_25, pl14_nml_26, pl14_nml_27, pl14_nml_28,
	pl14_nml_29, pl14_dm_19, pl14_dm_20, pl14_dm_21, pl14_dm_22, pl14_dm_23,
	pl14_dm_24, pl14_dm_25, pl14_dm_26, pl14_dm_27, pl14_dm_19, pl14_dm_21,
	pl14_nml_30, pl14_nml_31, pl14_dm_32, pl14_dm_33, pl14_dm_34, pl14_dm_35,
	pl14_dm_36, pl14_dm_37, pl14_dm_37, pl14_dm_39, pl14_dm_39, pl14_dm_41,
	pl14_dm_42, pl14_nml_52, pl14_dm_44, pl14_dm_45, pl14_dm_46, pl14_dm_47,
	pl14_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl14_win0, pl14_appear1, pl14_appear021, pl14_appear221, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 63: blocking_set (63 + no) */
const Sint32 pl14_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl14_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   216,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl14_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   217,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   224,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl14_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   225,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   232,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl14_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   216,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl14_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   216,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl14_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl14_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   262,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   216,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl14_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_16_loop ),
};

/* nml 17: pl14_sp84, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl14_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl14_nml_18[] = {
	CG_FRAME(     9,          0,    0,    0,   233,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl14_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl14_nml_19[] = {
	CG_FRAME(     3,          0,    0,    0,   233,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl14_nml_20[] = {
	CG_FRAME(     3,          0,    0,    0,   244,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_20_loop ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl14_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   299,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   300,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   302,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_30_loop ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl14_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   461,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   461,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   461,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl14_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   462,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   462,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   462,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl14_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_69_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_69_loop ),
};

/* nml 70: pl_mv112 */
const Sint32 pl14_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl14_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   301,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   258,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_31_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_31_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl14_nml_62[] = {
	CG_FRAME(     3,          0,    0,    1,   870,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   871,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   872,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   873,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   874,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   875,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   876,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_62_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   876,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl14_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl14_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 36: pl14_appear0 */
const Sint32 pl14_nml_36[] = {
	CG_FRAME(    22,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333, 0x0020,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl14_appear020 */
const Sint32 pl14_nml_80[] = {
	CG_FRAME(    48,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: pl14_appear220 */
const Sint32 pl14_nml_81[] = {
	CG_FRAME(    16,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   439, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl14_nml_42[] = {
	CG_FRAME(    12,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_44[] = {
	CG_FRAME(     7,          0,    0,    0,   337, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   358, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   358, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl14_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   275, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   277,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   279,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   280,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl14_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl14_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl14_nml_35[] = {
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 60: pl_delta_set */
const Sint32 pl14_nml_60[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   803,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl14_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl14_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl14_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl14_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl14_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl14_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl14_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_28[] = {
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl14_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   458,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_29_loop ),
};

const Sint32 pl14_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   454,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   453,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   455,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl14_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl14_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

const Sint32 pl14_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   826,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   827,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   828,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   829,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   830,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   831,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   832,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   833,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   834,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   857,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   860,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   859,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   858,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   843,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   844,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   845,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   846,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   847,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   848,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   849,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   850,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   851,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   852,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   853,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   841,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   842,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   842,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   839,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   840,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   840,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_00 ),
};

const Sint32 pl14_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   826,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   827,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   826,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_01_loop ),
};

const Sint32 pl14_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   827,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   828,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   827,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   826,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl14_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   828,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   829,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   828,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   827,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   826,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_03_loop ),
};

const Sint32 pl14_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   830,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   831,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   830,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_04_loop ),
};

const Sint32 pl14_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   831,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   832,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   831,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   830,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl14_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   832,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   833,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   832,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   831,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   830,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_06_loop ),
};

const Sint32 pl14_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   835,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   836,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   835,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_07_loop ),
};

const Sint32 pl14_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   836,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   837,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   836,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   835,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_08_loop ),
};

const Sint32 pl14_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   837,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   838,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   837,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   836,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   835,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_09_loop ),
};

const Sint32 pl14_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   832,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl14_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   844,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl14_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   845,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl14_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl14_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   848,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl14_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   849,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   850,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl14_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   851,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   852,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl14_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   853,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl14_dm_27 ),
};

const Sint32 pl14_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   834,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   834,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_32_loop ),
};

const Sint32 pl14_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   832,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   857,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   859,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   858,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   857,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   859,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   858,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   845,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl14_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   846,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl14_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl14_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   463,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   465,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl14_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   266,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   268,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl14_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl14_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   459,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   877,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   878,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   879,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_45_loop ),
};

const Sint32 pl14_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   841,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   842,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_23_loop ),
};

const Sint32 pl14_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   839,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   840,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   852,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl14_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   843,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl14_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   844,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl14_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   845,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl14_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   846,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl14_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   847,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl14_dm_42 ),
};

const Sint32 pl14_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   844,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   845,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   250,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   253,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl14_dm_26[] = {
	CG_FRAME(    14,          0,    0,    0,   854,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   855,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   856,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   855,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl14_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,   263,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   261,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl14_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   826,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   861,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   862,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   863, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   865,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   866,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   867, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   868,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   869,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   263,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   261,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl14_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   826,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   861,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   862,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   863, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   865,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   866,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   867, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   868,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   869,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_48_loop ),
};

const Sint32 pl14_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   669, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   670,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   671,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   672,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   673, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   679,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   680,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   681,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_00_loop ),
};

const Sint32 pl14_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   251,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x00002c0c,
};

/* own 44: pl14_sp81 (44 + atck_level) */
const Sint32 pl14_own_44[] = {
	CG_FRAME(     4,          0,    0,    1,   693, 0x3021,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   694,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   695, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x1031,  48,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   696,     -1,  48,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  48,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   698,     -1,  48,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_44_loop ),
};

const Sint32 pl14_own_45[] = {
	CG_FRAME(     4,          0,    0,    1,   693, 0x3021,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   694,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   695, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x1031,  48,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   696,     -1,  48,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  48,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   698,     -1,  48,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_45_loop ),
};

const Sint32 pl14_own_46[] = {
	CG_FRAME(     4,          0,    0,    1,   693, 0x3021,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   694,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   695, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x1031,  48,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   696,     -1,  48,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  48,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   698,     -1,  48,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_46_loop ),
};

/* own 47: pl14_sp82 */
const Sint32 pl14_own_47[] = {
	CG_FRAME(     3,          0,    0,    0,   699, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   216, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 43: pl14_sp81 */
const Sint32 pl14_own_43[] = {
	CG_FRAME(     3,          0,    0,    1,   700,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   701,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   702,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   703,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   704,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   705,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* own 37: pl14_sp80 (37 + atck_level) */
const Sint32 pl14_own_37[] = {
	CG_FRAME(     2,          0,    0,    1,   255,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   243,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   245, 0x143c,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   692,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 40: pl14_sp80 (40 + atck_level) */
const Sint32 pl14_own_40[] = {
	CG_FRAME(     2,          0,    0,    1,   255,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   243,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   234, 0x143c,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   692,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   692,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,   233, 0x3021,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   234,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   239,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   240,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x000030a8,
};

/* own 22: pl14_sp60 (22 + atck_level) */
const Sint32 pl14_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   700, 0x3021,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   701,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   703,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   704,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   706,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   706,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 25: pl14_sp61 (25 + atck_level) */
const Sint32 pl14_own_25[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_25_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  48,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  48,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  48,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_25_loop ),
};

const Sint32 pl14_own_26[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,   3,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_26_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  48,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  48,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  48,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_26_loop ),
};

const Sint32 pl14_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,   3,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_27_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  48,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  48,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  48,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_27_loop ),
};

/* own 28: pl14_sp62 (28 + atck_level) */
const Sint32 pl14_own_28[] = {
	CG_FRAME(     5,          0,    0,    0,   707,     -1,   3,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   216, 0x1440,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_28_loop ),
};

/* own 48: pl14_sp90 */
const Sint32 pl14_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   700, 0x301f,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   701,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   702,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   703,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   706,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 49: pl14_sp93 (49 + atck_level) */
const Sint32 pl14_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x302b,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_49_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  52,   35,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  52,   35,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_49_loop ),
};

const Sint32 pl14_own_50[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x302b,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  52,   49,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  52,   50,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  52,   49,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_50_loop ),
};

const Sint32 pl14_own_51[] = {
	CG_FRAME(     2,          0,    0,    0,   707, 0x3028,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696, 0x302b,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_51_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  52,   51,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  52,   52,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   698,     -1,  52,   51,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_51_loop ),
};

/* own 52: pl14_sp94 */
const Sint32 pl14_own_52[] = {
	CG_FRAME(     5,          0,    0,    0,   707, 0x1441,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     5,          0,    0,    0,   216, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
};

const Sint32 pl14_own_52_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_NEXT( pl14_own_52_loop ),
};

/* own 3: pl14_sp10 */
const Sint32 pl14_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   316, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 7: pl14_sp30 (7 + atck_level) */
const Sint32 pl14_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   756,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   757,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   759, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759, 0x301c,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   762,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   763, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   763, 0x301d,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   764,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   765,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   766,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   767,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   768,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   769,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   770, 0x3029,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   770, 0x301e,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   771,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   773,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   774,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   775,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   776,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   783,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_07_loop ),
};

const Sint32 pl14_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   756,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   757,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   759, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   759, 0x1050,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759, 0x301c,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   762,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   763, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   763, 0x1050,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   763, 0x301d,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   764,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   765,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   766,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   767,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   768,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   769,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   770, 0x3029,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   770, 0x1050,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770, 0x301e,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   771,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   773,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   774,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   775,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   776,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   783,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_08_loop ),
};

const Sint32 pl14_own_09[] = {
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   756,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   757,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   759, 0x3029,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   759, 0x1050,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759, 0x301c,  46,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   762,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   763, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   763, 0x1050,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   763, 0x301d,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   764,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   765,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   766,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   767,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   768,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   769,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   770, 0x3029,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   770, 0x1050,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770, 0x301e,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   771,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   773,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   774,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   775,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   776,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  49,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   783,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_09_loop ),
};

/* own 31: pl14_sp70 (31 + atck_level) */
const Sint32 pl14_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   720, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   723,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   724,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   725,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726, 0x302b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   727,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
};

const Sint32 pl14_own_31_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   729,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   731,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_NEXT( pl14_own_31_loop ),
};

const Sint32 pl14_own_32[] = {
	CG_FRAME(     5,          0,    0,    0,   720, 0x301a,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   722,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   723,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   724,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   725,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726, 0x302b,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     1,          0,    0,    0,   727,     -1,  51,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
};

const Sint32 pl14_own_32_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   729,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   731,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_NEXT( pl14_own_32_loop ),
};

const Sint32 pl14_own_33[] = {
	CG_FRAME(     5,          0,    0,    0,   720, 0x301a,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   722,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   723,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   724,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   725,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726, 0x302b,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     1,          0,    0,    0,   727,     -1,  51,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
};

const Sint32 pl14_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   729,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   731,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_NEXT( pl14_own_33_loop ),
};

/* own 34: pl14_sp71 (34 + atck_level) */
const Sint32 pl14_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

const Sint32 pl14_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   729,     -1,   1,   62,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

const Sint32 pl14_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   729,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,   1,   44,   0,     0,   0,     0,   0,        0,     0,      0,   20,    21 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,    21 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl14_nml_71[] = {
	CG_FRAME(     2,          1,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   5,      136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   474,     -1,  32,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl14_nml_72[] = {
	CG_FRAME(     2,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,  36,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  36,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl14_nage0 */
const Sint32 pl14_own_53[] = {
	CG_FRAME(    10,          0,    0,    0,   785,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   786, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   787,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   788,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   789,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   790,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   791, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   792, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   793,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   794,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   795,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   796,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   797,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   798,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   799,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   800,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   801,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   802,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
};

const Sint32 pl14_own_53_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_53_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl14_nml_54[] = {
	CG_FRAME(     2,          0,    0,    0,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl14_nml_55[] = {
	CG_FRAME(     4,          0,    0,    0,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl14_nml_56[] = {
	CG_FRAME(     1,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 54: pl14_nage0 */
const Sint32 pl14_own_54[] = {
	CG_FRAME(    10,          0,    0,    0,   803,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -8,    0,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,  -23,    0,   805, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -31,    0,   806,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,   -5,    2,   807, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   807, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   807,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   808,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   809,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   810,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   811,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   812,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   813,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   814,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   815,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   816,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   817,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

const Sint32 pl14_own_54_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   818,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_54_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl14_nml_58[] = {
	CG_FRAME(     7,          0,    0,    1,   819, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   820,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   821,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   822,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   823,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   824, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
};

const Sint32 pl14_nml_58_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   824,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_NEXT( pl14_nml_58_loop ),
};

/* own 55: pl14_jnage1 */
const Sint32 pl14_own_55[] = {
	CG_FRAME(     1,          0,    0,    0,   825, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   825, 0x1434,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   825,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   692, 0x143a,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   249,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 56: pl14_spa0 */
const Sint32 pl14_own_56[] = {
	CG_FRAME(     2,          0,    0,    0,   682, 0x3019,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   683,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    6,    0,   684,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    6,    0,   685,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    6,    1,   686, 0x302a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   687,     -1,   1,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   688,     -1,   1,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   689, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 4: pl14_sp20 (4 + atck_level) */
const Sint32 pl14_own_04[] = {
	CG_FRAME(     3,          0,    0,    0,   682, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   683,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   684,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    1,   686, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   687,     -1,   1,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   688,     -1,   1,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   689, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_04_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_04_loop ),
};

const Sint32 pl14_own_05[] = {
	CG_FRAME(     3,          0,    0,    0,   682, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   683,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   684,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    1,   686, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   687,     -1,   1,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   688,     -1,   1,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   689, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_05_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_05_loop ),
};

const Sint32 pl14_own_06[] = {
	CG_FRAME(     3,          0,    0,    0,   682, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   683,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   683,     -1,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   684,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    1,   686, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   687,     -1,   1,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   688,     -1,   1,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   689, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_06_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_06_loop ),
};

/* own 10: pl14_sp40 (10 + atck_level) */
const Sint32 pl14_own_10[] = {
	CG_FRAME(     1,          0,    0,    1,   711, 0x143f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   711, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   712,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   713,     -1,   1,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   716, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_10_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   717,     -1,  50,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   718,     -1,  50,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   719,     -1,  50,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_10_loop ),
};

const Sint32 pl14_own_11[] = {
	CG_FRAME(     1,          0,    0,    1,   711, 0x143f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   711, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   712,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   713,     -1,   1,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   716, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_11_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   717,     -1,  50,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   718,     -1,  50,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   719,     -1,  50,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_11_loop ),
};

const Sint32 pl14_own_12[] = {
	CG_FRAME(     1,          0,    0,    1,   711, 0x143f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   711, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   712,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   713,     -1,   1,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   716, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_12_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   717,     -1,  50,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   718,     -1,  50,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   719,     -1,  50,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_12_loop ),
};

/* own 13: pl14_sp42 (13 + atck_level); own 15: pl14_jnage3 */
const Sint32 pl14_own_13[] = {
	CG_FRAME(     5,          0,    0,    0,   216, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_13_loop ),
};

/* own 16: pl14_sp50 (16 + atck_level) */
const Sint32 pl14_own_16[] = {
	CG_FRAME(     4,          0,    0,    1,   216, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   216,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   711, 0x143f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712, 0x3020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   713,     -1,   1,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716, 0x302b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_16_loop[] = {
	CG_FRAME(     5,          0,    0,    2,   717,     -1,  50,   30,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     5,          0,    0,    2,   718,     -1,  50,   31,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    2,   719,     -1,  50,   30,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_NEXT( pl14_own_16_loop ),
};

const Sint32 pl14_own_17[] = {
	CG_FRAME(     4,          0,    0,    1,   216, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   216,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   711, 0x143f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712, 0x3020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   713,     -1,   1,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716, 0x302b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_17_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   717,     -1,  50,   53,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    2,   718,     -1,  50,   54,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   719,     -1,  50,   53,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_NEXT( pl14_own_17_loop ),
};

/* own 19: pl14_sp54 (19 + atck_level) */
const Sint32 pl14_own_19[] = {
	CG_FRAME(     2,          0,    0,    2,   717,     -1,   1,   32,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(    20,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
};

const Sint32 pl14_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   741, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   741,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   742,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   743,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   744,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   745,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   746,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   747,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   748,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   749,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   750,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   751, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   751, 0x302b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   754,     -1,  50,   31,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
};

const Sint32 pl14_own_18_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   752,     -1,  50,   55,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    2,   753,     -1,  50,   56,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   754,     -1,  50,   55,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_NEXT( pl14_own_18_loop ),
};

const Sint32 pl14_own_21[] = {
	CG_FRAME(     2,          0,    0,    2,   752,     -1,   1,   32,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(    20,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
};

const Sint32 pl14_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   467, 0x1120,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468,     -1,  30,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   469,     -1,  30,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   495, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  31,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,  31,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_02[] = {
	CG_FRAME(     2,          3,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   5,      136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  32,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   613,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_04[] = {
	CG_FRAME(     2,          1,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   5,      136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   474,     -1,  32,   72,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_05[] = {
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,  33,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  33,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  33,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   505,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  34,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,  34,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   507,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   508, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  35,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   510,     -1,  35,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_08[] = {
	CG_FRAME(     3,          4,    0,    0,   600,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601, 0x1224,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   602,     -1,  59,   68,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   603,     -1,  59,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   619,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   620,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   621,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   622, 0x1224,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   623,     -1,  57,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   624,     -1,  57,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   625,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   626,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   627,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   628,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   629, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   629,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,  36,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,  36,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_11[] = {
	CG_FRAME(     3,          0,   10,    0,   513,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    9,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    9,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x1325,  37,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   518,     -1,  37,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   524,     -1,  38,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   525,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   526,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   522,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   632,     -1,  39,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   633,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   634,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   527,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,  39,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   530,     -1,  39,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   531,     -1,  39,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,  39,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   533,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   534,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   535,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   536, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   537,     -1,  40,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   538,     -1,  40,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   536,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   262,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   637, 0x1430,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638, 0x1224,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_16_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   639,     -1,  60,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   640,     -1,  60,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_atck_16_loop ),
};

/* atck 30: pl14_sit_k02 */
const Sint32 pl14_atck_30[] = {
	CG_FRAME(     5,          0,    0,    1,   641,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   642,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   643,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   644,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   644,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_17[] = {
	CG_FRAME(     3,          4,    0,    0,   539,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   541,     -1,  41,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   542,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   543,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   544,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   256,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   555, 0x1120,   3,    0,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  42,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   13,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  42,   13,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   13,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  42,   13,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   13,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   555,     -1,  42,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   555, 0x1120,   3,    0,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  42,   17,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   17,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  42,   17,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   17,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  42,   17,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  42,   17,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   555,     -1,  42,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   548,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x1221,   3,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  43,   63,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  43,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   558,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_25[] = {
	CG_FRAME(     3,          0,    0,    0,   548,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x1221,   3,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  43,   64,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  43,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   558,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,   548,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x1322,   3,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   550,     -1,  43,   15,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  43,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   558,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_26[] = {
	CG_FRAME(     5,          0,    0,    0,   548,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x1322,   3,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   550,     -1,  43,   19,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  43,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   558,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   3,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555, 0x1123,   3,    0,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   556,     -1,  44,   14,   4,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  44,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   554,     -1,  44,    0,   3,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   3,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555, 0x1123,   3,    0,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   556,     -1,  44,   18,   4,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  44,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   554,     -1,  44,    0,   3,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   3,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   646,     -1,  45,   16,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   647,     -1,  45,   16,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   648,     -1,  45,   16,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   645,     -1,   3,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_28[] = {
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   3,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   666,     -1,  45,   16,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   667,     -1,  45,   16,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668,     -1,  45,   16,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   665,     -1,   3,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   3,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561, 0x1325,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,  61,   70,   4,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,  61,   70,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   564,     -1,  61,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   565,     -1,  61,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   566,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   567,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 *const pl14_shot_tbl[] = {
	pl14_shot_00, pl14_shot_01, pl14_shot_02, pl14_shot_03, pl14_shot_04, pl14_shot_04,
	pl14_shot_04, pl14_shot_07, pl14_shot_08, pl14_shot_09, pl14_shot_10, pl14_shot_11,
	pl14_shot_12, pl14_shot_13, pl14_shot_13, pl14_shot_15, 0,
};

const Sint32 pl14_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_00_loop ),
};

const Sint32 pl14_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_01_loop ),
};

const Sint32 pl14_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_02_loop ),
};

const Sint32 pl14_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    39,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_07_loop ),
};

const Sint32 pl14_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_08_loop ),
};

const Sint32 pl14_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   12,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,   13,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_09_loop ),
};

const Sint32 pl14_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_10_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     6,     -1,   1,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_10_loop ),
};

const Sint32 pl14_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   16,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_11_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     6,     -1,   1,   17,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_11_loop ),
};

const Sint32 pl14_shot_12[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
};

const Sint32 pl14_shot_12_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_12_loop ),
};

const Sint32 pl14_shot_13[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    45,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 pl14_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
};

const Sint32 *const pl14_ef_tbl[] = {
	pl14_ef_00, pl14_ef_01, pl14_ef_02, pl14_ef_03, pl14_ef_04, pl14_ef_05,
	pl14_ef_06, pl14_ef_07, pl14_ef_00, pl14_ef_09, pl14_ef_10, pl14_ef_11,
	pl14_ef_12, pl14_ef_13, pl14_ef_14, pl14_ef_15, pl14_ef_16, pl14_ef_17,
	pl14_ef_18, pl14_ef_19, pl14_ef_20, pl14_ef_21, pl14_ef_22, pl14_ef_23,
	pl14_ef_23, pl14_ef_25, pl14_ef_25, pl14_ef_27, pl14_ef_28, pl14_ef_28,
	pl14_ef_30, 0,
};

const Sint32 pl14_ef_23[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl14_ef_25[] = {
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
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    55,     -1 ),
	CG_NEXT( pl14_ef_25 ),
};

const Sint32 pl14_ef_28[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl14_ef_27[] = {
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
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    86,     -1 ),
	CG_NEXT( pl14_ef_27 ),
};

const Sint32 pl14_ef_30[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl14_ef_01[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl14_ef_02[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl14_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl14_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl14_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl14_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   100,     -1 ),
};

const Sint32 pl14_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   101,     -1 ),
};

const Sint32 pl14_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   102,     -1 ),
};

const Sint32 pl14_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   103,     -1 ),
};

const Sint32 pl14_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   104,     -1 ),
};

const Sint32 pl14_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   105,     -1 ),
};

const Sint32 pl14_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   106,     -1 ),
};

const Sint32 pl14_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   107,     -1 ),
};

const Sint32 pl14_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl14_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   109,     -1 ),
};

const Sint32 pl14_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl14_ef_17[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   126,     -1 ),
};

const Sint32 pl14_ef_18[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   142,     -1 ),
	CG_NEXT( pl14_ef_18 ),
};

const Sint32 pl14_ef_19[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   148,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl14_ef_20[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   161,     -1 ),
};

const Sint32 pl14_ef_20_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   171,     -1 ),
	CG_NEXT( pl14_ef_20_loop ),
};

const Sint32 pl14_ef_21[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   196,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   197,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   198,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   199,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl14_ef_22[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   172,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   174,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   175,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   176,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   177,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   178,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   179,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   181,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   184,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

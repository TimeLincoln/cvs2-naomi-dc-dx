/* Nakoruru (fighter 30): the animations, PL1E_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl1e_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl1e_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl1e.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl1e_GROUP_tbl     a group's animations
   pl1e_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl1e_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl1e_shot_NN, pl1e_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl1e_unused_NN     frames that nothing reaches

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

extern const Sint32 pl1e_nml_00[], pl1e_nml_01[], pl1e_nml_02[], pl1e_nml_03[], pl1e_nml_04[], pl1e_nml_05[],
	pl1e_nml_06[], pl1e_nml_06_loop[], pl1e_nml_07[], pl1e_nml_08[], pl1e_nml_09[], pl1e_nml_09_loop[],
	pl1e_nml_10[], pl1e_nml_11[], pl1e_nml_12[], pl1e_nml_12_loop[], pl1e_nml_13[], pl1e_nml_14[],
	pl1e_nml_15[], pl1e_nml_15_loop[], pl1e_nml_16[], pl1e_nml_16_loop[], pl1e_nml_17[], pl1e_nml_17_loop[],
	pl1e_nml_18[], pl1e_nml_51[], pl1e_nml_19[], pl1e_nml_19_loop[], pl1e_nml_20[], pl1e_nml_20_loop[],
	pl1e_nml_32[], pl1e_nml_34[], pl1e_nml_37[], pl1e_nml_38[], pl1e_nml_33[], pl1e_nml_35[], pl1e_nml_21[],
	pl1e_nml_22[], pl1e_nml_23[], pl1e_nml_23_loop[], pl1e_nml_24[], pl1e_nml_25[], pl1e_nml_26[],
	pl1e_nml_26_loop[], pl1e_nml_27[], pl1e_nml_28[], pl1e_nml_29[], pl1e_nml_29_loop[], pl1e_nml_64[],
	pl1e_nml_65[], pl1e_nml_66[], pl1e_nml_69[], pl1e_nml_70[], pl1e_nml_67[], pl1e_nml_68[], pl1e_nml_30[],
	pl1e_nml_30_loop[], pl1e_nml_31[], pl1e_nml_31_loop[], pl1e_nml_39[], pl1e_nml_39_loop[], pl1e_nml_40[],
	pl1e_nml_36[], pl1e_nml_80[], pl1e_nml_44[], pl1e_nml_45[], pl1e_nml_46[], pl1e_nml_47[], pl1e_nml_42[],
	pl1e_nml_42_loop[], pl1e_dm_00[], pl1e_dm_01[], pl1e_dm_01_loop[], pl1e_dm_02[], pl1e_dm_02_loop[],
	pl1e_dm_03[], pl1e_dm_03_loop[], pl1e_dm_04[], pl1e_dm_04_loop[], pl1e_dm_05[], pl1e_dm_05_loop[],
	pl1e_dm_06[], pl1e_dm_06_loop[], pl1e_dm_07[], pl1e_dm_07_loop[], pl1e_dm_08[], pl1e_dm_08_loop[],
	pl1e_dm_09[], pl1e_dm_09_loop[], pl1e_dm_34[], pl1e_dm_19[], pl1e_dm_19_loop[], pl1e_dm_20[],
	pl1e_dm_20_loop[], pl1e_dm_21[], pl1e_dm_22[], pl1e_dm_27[], pl1e_dm_32[], pl1e_dm_32_loop[], pl1e_dm_33[],
	pl1e_dm_33_loop[], pl1e_nml_61[], pl1e_nml_62[], pl1e_nml_62_loop[], pl1e_nml_52[], pl1e_dm_44[],
	pl1e_dm_35[], pl1e_dm_45[], pl1e_dm_23[], pl1e_dm_23_loop[], pl1e_dm_46[], pl1e_dm_36[], pl1e_dm_37[],
	pl1e_dm_39[], pl1e_dm_41[], pl1e_dm_42[], pl1e_dm_24[], pl1e_dm_24_loop[], pl1e_dm_26[], pl1e_dm_25[],
	pl1e_dm_25_loop[], pl1e_dm_47[], pl1e_dm_47_loop[], pl1e_dm_48[], pl1e_dm_48_loop[], pl1e_own_00[],
	pl1e_own_00_loop[], pl1e_own_03[], pl1e_own_01[], pl1e_atck_00[], pl1e_atck_01[], pl1e_atck_02[],
	pl1e_atck_03[], pl1e_atck_04[], pl1e_atck_05[], pl1e_atck_06[], pl1e_atck_07[], pl1e_atck_08[],
	pl1e_atck_09[], pl1e_atck_10[], pl1e_atck_11[], pl1e_atck_12[], pl1e_atck_13[], pl1e_atck_14[],
	pl1e_atck_15[], pl1e_atck_16[], pl1e_atck_17[], pl1e_atck_18[], pl1e_atck_18_loop[], pl1e_atck_24[],
	pl1e_atck_24_loop[], pl1e_atck_19[], pl1e_atck_20[], pl1e_atck_26[], pl1e_atck_21[], pl1e_atck_21_loop[],
	pl1e_atck_27[], pl1e_atck_27_loop[], pl1e_atck_22[], pl1e_atck_22_loop[], pl1e_atck_23[], pl1e_atck_29[],
	pl1e_atck_30[], pl1e_nml_50[], pl1e_nml_54[], pl1e_nml_55[], pl1e_nml_56[], pl1e_nml_57[], pl1e_own_02[],
	pl1e_own_04[], pl1e_own_05[], pl1e_own_06[], pl1e_own_07[], pl1e_own_12[], pl1e_own_12_loop[],
	pl1e_own_10[], pl1e_own_10_loop[], pl1e_own_11[], pl1e_own_15[], pl1e_own_15_loop[], pl1e_own_16[],
	pl1e_own_16_loop[], pl1e_own_17[], pl1e_own_17_loop[], pl1e_own_18[], pl1e_own_19[], pl1e_own_20[],
	pl1e_own_39[], pl1e_own_40[], pl1e_own_21[], pl1e_own_21_loop[], pl1e_own_41[], pl1e_own_42[],
	pl1e_own_43[], pl1e_own_44[], pl1e_own_45[], pl1e_own_48[], pl1e_own_48_loop[], pl1e_own_49[],
	pl1e_own_50[], pl1e_own_51[], pl1e_own_52[], pl1e_own_53[], pl1e_own_53_loop[], pl1e_own_55[],
	pl1e_own_56[], pl1e_own_57[], pl1e_own_58[], pl1e_own_58_loop[], pl1e_own_24[], pl1e_own_25[],
	pl1e_own_26[], pl1e_own_27[], pl1e_own_28[], pl1e_own_29[], pl1e_own_30[], pl1e_own_30_loop[],
	pl1e_own_31[], pl1e_own_32[], pl1e_own_33[], pl1e_own_34[], pl1e_own_35[], pl1e_own_36[], pl1e_own_61[],
	pl1e_nml_71[], pl1e_nml_72[], pl1e_ef_19[], pl1e_ef_20[], pl1e_ef_21[], pl1e_ef_22[], pl1e_ef_23[],
	pl1e_ef_24[], pl1e_ef_01[], pl1e_ef_01_loop[], pl1e_ef_00[], pl1e_ef_02[], pl1e_ef_03[], pl1e_ef_05[],
	pl1e_ef_06[], pl1e_ef_06_loop[], pl1e_ef_07[], pl1e_ef_08[], pl1e_ef_09[], pl1e_ef_10[], pl1e_ef_11[],
	pl1e_ef_12[], pl1e_ef_16[], pl1e_ef_17[], pl1e_ef_13[], pl1e_ef_18[], pl1e_ef_14[], pl1e_ef_15[],
	pl1e_ef_25[], pl1e_ef_26[], pl1e_ef_27[], pl1e_ef_27_loop[], pl1e_unused_00[], pl1e_unused_01[],
	pl1e_unused_02[], pl1e_unused_03[], pl1e_unused_04[], pl1e_unused_05[], pl1e_unused_06[], pl1e_unused_07[],
	pl1e_unused_08[], pl1e_unused_09[], pl1e_unused_10[], pl1e_unused_11[], pl1e_unused_12[], pl1e_shot_00[],
	pl1e_shot_00_loop[], pl1e_shot_01[], pl1e_shot_01_loop[], pl1e_shot_02[], pl1e_shot_02_loop[],
	pl1e_shot_10[], pl1e_shot_11[], pl1e_shot_04[], pl1e_shot_04_loop[], pl1e_shot_07[], pl1e_shot_12[],
	pl1e_shot_13[], pl1e_shot_14[], pl1e_shot_15[];
extern const Sint32 *const pl1e_unk_04[], *const pl1e_nml_tbl[], *const pl1e_own_tbl[], *const pl1e_atck_tbl[],
	*const pl1e_dm_tbl[], *const pl1e_ef_tbl[], *const pl1e_shot_tbl[];
extern const Sint32 *const *const pl1e_grp_tbl[];
extern const void *const pl1e_char_head[];

const void *const pl1e_char_head[] = {
	pl1e_grp_tbl, pl1e_unk_04, pl1e_shot_tbl, pl1e_ef_tbl,
};

const Sint32 *const pl1e_unk_04[] = {
	pl1e_nml_00, pl1e_own_00, pl1e_own_01, 0,
};

const Sint32 *const *const pl1e_grp_tbl[] = {
	pl1e_nml_tbl, pl1e_dm_tbl, pl1e_own_tbl, pl1e_atck_tbl, pl1e_nml_tbl, pl1e_dm_tbl,
	pl1e_own_tbl, pl1e_atck_tbl, pl1e_nml_tbl, pl1e_dm_tbl, pl1e_own_tbl, pl1e_atck_tbl,
};

const Sint32 *const pl1e_nml_tbl[] = {
	pl1e_nml_00, pl1e_nml_01, pl1e_nml_02, pl1e_nml_03, pl1e_nml_04, pl1e_nml_05,
	pl1e_nml_06, pl1e_nml_07, pl1e_nml_08, pl1e_nml_09, pl1e_nml_10, pl1e_nml_11,
	pl1e_nml_12, pl1e_nml_13, pl1e_nml_14, pl1e_nml_15, pl1e_nml_16, pl1e_nml_17,
	pl1e_nml_18, pl1e_nml_19, pl1e_nml_20, pl1e_nml_21, pl1e_nml_22, pl1e_nml_23,
	pl1e_nml_24, pl1e_nml_25, pl1e_nml_26, pl1e_nml_27, pl1e_nml_28, pl1e_nml_29,
	pl1e_nml_30, pl1e_nml_31, pl1e_nml_32, pl1e_nml_33, pl1e_nml_34, pl1e_nml_35,
	pl1e_nml_36, pl1e_nml_37, pl1e_nml_38, pl1e_nml_39, pl1e_nml_40, pl1e_nml_02,
	pl1e_nml_42, pl1e_nml_42, pl1e_nml_44, pl1e_nml_45, pl1e_nml_46, pl1e_nml_47,
	pl1e_nml_45, pl1e_nml_46, pl1e_nml_50, pl1e_nml_51, pl1e_nml_52, pl1e_nml_52,
	pl1e_nml_54, pl1e_nml_55, pl1e_nml_56, pl1e_nml_57, pl1e_nml_50, pl1e_nml_50,
	pl1e_nml_00, pl1e_nml_61, pl1e_nml_62, pl1e_nml_00, pl1e_nml_64, pl1e_nml_65,
	pl1e_nml_66, pl1e_nml_67, pl1e_nml_68, pl1e_nml_69, pl1e_nml_70, pl1e_nml_71,
	pl1e_nml_72, pl1e_nml_00, pl1e_nml_00, pl1e_nml_00, pl1e_nml_00, pl1e_nml_00,
	pl1e_nml_00, pl1e_nml_00, pl1e_nml_80, 0,
};

const Sint32 *const pl1e_own_tbl[] = {
	pl1e_own_00, pl1e_own_01, pl1e_own_02, pl1e_own_03, pl1e_own_04, pl1e_own_05,
	pl1e_own_06, pl1e_own_07, pl1e_own_07, pl1e_own_07, pl1e_own_10, pl1e_own_11,
	pl1e_own_12, pl1e_own_12, pl1e_own_12, pl1e_own_15, pl1e_own_16, pl1e_own_17,
	pl1e_own_18, pl1e_own_19, pl1e_own_20, pl1e_own_21, pl1e_own_21, pl1e_own_21,
	pl1e_own_24, pl1e_own_25, pl1e_own_26, pl1e_own_27, pl1e_own_28, pl1e_own_29,
	pl1e_own_30, pl1e_own_31, pl1e_own_32, pl1e_own_33, pl1e_own_34, pl1e_own_35,
	pl1e_own_36, pl1e_own_36, pl1e_own_36, pl1e_own_39, pl1e_own_40, pl1e_own_41,
	pl1e_own_42, pl1e_own_43, pl1e_own_44, pl1e_own_45, pl1e_own_45, pl1e_own_45,
	pl1e_own_48, pl1e_own_49, pl1e_own_50, pl1e_own_51, pl1e_own_52, pl1e_own_53,
	pl1e_own_53, pl1e_own_55, pl1e_own_56, pl1e_own_57, pl1e_own_58, pl1e_own_58,
	pl1e_own_58, pl1e_own_61, pl1e_nml_00, 0,
};

const Sint32 *const pl1e_atck_tbl[] = {
	pl1e_atck_00, pl1e_atck_01, pl1e_atck_02, pl1e_atck_03, pl1e_atck_04, pl1e_atck_05,
	pl1e_atck_06, pl1e_atck_07, pl1e_atck_08, pl1e_atck_09, pl1e_atck_10, pl1e_atck_11,
	pl1e_atck_12, pl1e_atck_13, pl1e_atck_14, pl1e_atck_15, pl1e_atck_16, pl1e_atck_17,
	pl1e_atck_18, pl1e_atck_19, pl1e_atck_20, pl1e_atck_21, pl1e_atck_22, pl1e_atck_23,
	pl1e_atck_24, pl1e_atck_19, pl1e_atck_26, pl1e_atck_27, pl1e_atck_22, pl1e_atck_29,
	pl1e_atck_30, 0,
};

const Sint32 *const pl1e_dm_tbl[] = {
	pl1e_dm_00, pl1e_dm_01, pl1e_dm_02, pl1e_dm_03, pl1e_dm_04, pl1e_dm_05,
	pl1e_dm_06, pl1e_dm_07, pl1e_dm_08, pl1e_dm_09, pl1e_nml_21, pl1e_nml_22,
	pl1e_nml_23, pl1e_nml_24, pl1e_nml_25, pl1e_nml_26, pl1e_nml_27, pl1e_nml_28,
	pl1e_nml_29, pl1e_dm_19, pl1e_dm_20, pl1e_dm_21, pl1e_dm_22, pl1e_dm_23,
	pl1e_dm_24, pl1e_dm_25, pl1e_dm_26, pl1e_dm_27, pl1e_dm_19, pl1e_dm_21,
	pl1e_nml_30, pl1e_nml_31, pl1e_dm_32, pl1e_dm_33, pl1e_dm_34, pl1e_dm_35,
	pl1e_dm_36, pl1e_dm_37, pl1e_dm_37, pl1e_dm_39, pl1e_dm_39, pl1e_dm_41,
	pl1e_dm_42, pl1e_nml_52, pl1e_dm_44, pl1e_dm_45, pl1e_dm_46, pl1e_dm_47,
	pl1e_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl1e_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl1e_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    2,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    4,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    6,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1e_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1e_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl1e_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1e_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1e_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1e_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1e_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   139,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   132,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1e_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_16_loop ),
};

/* nml 17: pl1e_spb5, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl1e_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl1e_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1e_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1e_nml_19[] = {
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   127,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_19_loop ),
};

/* nml 20: pl1e_spb3, pl_mv030, pl_mv039 */
const Sint32 pl1e_nml_20[] = {
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1e_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl1e_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl1e_nml_37[] = {
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   158, 0x1437,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl1e_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   134,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1e_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl1e_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1e_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1e_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1e_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1e_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1e_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1e_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   148,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   147,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl1e_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   282,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1e_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   282,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   281,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_29_loop ),
};

const Sint32 pl1e_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   278,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   279,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   280,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   281,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   282,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   281,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl1e_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl1e_nml_70[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl1e_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   165,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   165,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl1e_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   376,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   376,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   376,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl1e_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   133,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl1e_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   133,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   134,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1e_nml_39[] = {
	CG_FRAME(     6,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1e_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 36: pl1e_app_int */
const Sint32 pl1e_nml_36[] = {
	CG_FRAME(    16,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl1e_app_int */
const Sint32 pl1e_nml_80[] = {
	CG_FRAME(    84,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    54,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

const Sint32 pl1e_nml_44[] = {
	CG_FRAME(    26,          0,    0,    1,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   198, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_47[] = {
	CG_FRAME(    42,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    54,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(  -128,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1e_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   187,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   188, 0x1440,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   189,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   191,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_42_loop ),
};

const Sint32 pl1e_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   626,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   627,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   628,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   629,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   630,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   631,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   632,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   633,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   634,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   656,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   655,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   642,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   643,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   644,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   645,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   646,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   647,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   648,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   649,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   650,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   651,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   651,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   640,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   641,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   641,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   641,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   641,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   639,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_00 ),
};

const Sint32 pl1e_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   626,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   627,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   626,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_01_loop ),
};

const Sint32 pl1e_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   628,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   627,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   626,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl1e_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   628,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   629,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   628,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   626,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_03_loop ),
};

const Sint32 pl1e_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   630,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   630,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_04_loop ),
};

const Sint32 pl1e_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   632,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   630,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1e_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   632,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   633,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   632,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   630,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_06_loop ),
};

const Sint32 pl1e_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   635,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   635,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_07_loop ),
};

const Sint32 pl1e_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   636,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   637,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   635,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_08_loop ),
};

const Sint32 pl1e_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   638,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   637,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   635,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_09_loop ),
};

const Sint32 pl1e_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   632,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl1e_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   643,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl1e_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   644,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl1e_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1e_dm_20[] = {
	CG_FRAME(     2,          0,    0,    0,   647,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl1e_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   647,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1e_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   648,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1e_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1e_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   649,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   650,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1e_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   651,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1e_dm_27 ),
};

const Sint32 pl1e_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   634,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   634,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_32_loop ),
};

const Sint32 pl1e_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   632,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl1e_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   645,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl1e_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl1e_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   285,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl1e_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   172,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   134,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_62_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl1e_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   183,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl1e_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   182,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   183,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   147,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl1e_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   282,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   663,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   664,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   640,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   641,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_23_loop ),
};

const Sint32 pl1e_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   639,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   649,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   650,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl1e_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   642,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl1e_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   643,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl1e_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   644,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl1e_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   645,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl1e_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   646,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl1e_dm_42 ),
};

const Sint32 pl1e_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   643,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   644,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1e_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   652,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   652,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   653,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   654,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   654,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   653,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1e_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,   141,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   143,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   133,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   133,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1e_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   626,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   659,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   660,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   661,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   662,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   648,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   649, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   650,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   651,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   141,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   143,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   133,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   133,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1e_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   626,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   659,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   660,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   661,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   662,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   648,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   649, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   650,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   651,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_48_loop ),
};

/* own 0: pl1e_nage_int */
const Sint32 pl1e_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   544,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   546,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   548,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   549,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   549, 0x1028,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    2,   550, 0x300b,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   544,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
};

const Sint32 pl1e_own_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   120,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_00_loop ),
};

/* own 3: ruten_mv01 */
const Sint32 pl1e_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 1: pl1e_nage_int */
const Sint32 pl1e_own_01[] = {
	CG_FRAME(     8,          0,    0,    0,   300,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,   42,    0,   301, 0x300b,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,   43,    0,   304,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   306,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   551,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   552,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   553,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     8,          0,   44,    3,   128,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   118,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   128,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   128,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   286, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   287,     -1,  28,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   288,     -1,  28,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     3,          0,    0,   -1,   286,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     3,          0,    0,   -1,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     2,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   313, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   314,     -1,  29,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   315,     -1,  29,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   316,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   313,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   408,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x1227,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  62,   50,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  62,   50,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_03[] = {
	CG_FRAME(     2,          3,    0,    0,   299,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1227,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,  32,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,  32,   24,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   423,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  30,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  30,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294, 0x1028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  31,   22,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  31,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   297,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   298,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_05[] = {
	CG_FRAME(     1,          0,    0,    0,   317,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322, 0x1028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,  29,   46,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  63,   47,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  63,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   300, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  33,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  33,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   332, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,  34,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334,     -1,  34,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_08[] = {
	CG_FRAME(     4,          0,    0,    0,   300, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  33,   51,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,  33,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   425,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  38,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1,  38,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   433,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   154, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   300,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  35,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306, 0x1025,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  36,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   336,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340, 0x1325,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  66,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,  67,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   344, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   345,     -1,  40,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   346,     -1,  40,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   347,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   344,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   344,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   434,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435, 0x1227,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436,     -1,  40,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,  40,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   440,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   348,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349, 0x1328,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,  41,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  41,   25,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   352,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   353,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   355, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   356,     -1,  42,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   357,     -1,  42,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   139,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_16[] = {
	CG_FRAME(     5,          0,    0,    0,   441, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  42,   53,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   443,     -1,  42,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   441,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,  43,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,  43,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   363,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   366, 0x1120,   3,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  44,   13,   4,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   368,     -1,  44,   13,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   366,     -1,   3,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_18_loop ),
};

const Sint32 pl1e_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   366, 0x1120,   3,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  44,   17,   4,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   368,     -1,  44,   17,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_24_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   366,     -1,   3,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_24_loop ),
};

const Sint32 pl1e_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   3,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445, 0x1227,   3,    0,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  68,   54,   4,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   447,     -1,  68,   54,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   448,     -1,  68,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   444,     -1,   3,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370, 0x1328,   3,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  45,   15,   4,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  45,   26,   4,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  45,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   3,    0,   3,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_26[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370, 0x1328,   3,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  45,   19,   4,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  45,   26,   4,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  45,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   3,    0,   3,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   376, 0x1123,   3,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  46,   14,   4,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   378,     -1,  46,   14,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   376,     -1,   3,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_21_loop ),
};

const Sint32 pl1e_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   376, 0x1123,   3,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  46,   18,   4,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   378,     -1,  46,   18,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   376,     -1,   3,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_27_loop ),
};

const Sint32 pl1e_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,   449, 0x1224,   3,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  46,   56,   4,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   451,     -1,  46,   56,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,   3,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_22_loop ),
};

const Sint32 pl1e_atck_23[] = {
	CG_FRAME(     6,          0,    0,    0,   379, 0x1325,   3,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  47,   16,   4,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,  47,   16,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   3,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   3,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_29[] = {
	CG_FRAME(     6,          0,    0,    0,   379, 0x1325,   3,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  47,   20,   4,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,  47,   20,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   3,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   3,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_30[] = {
	CG_FRAME(     4,          0,    0,    1,   131,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400, 0x143e,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407, 0x1328,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,   2,   27,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   2,   28,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,   2,   29,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,   2,   30,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   348, 0x1437,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   131,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl1e_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1e_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1e_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21 */
const Sint32 pl1e_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 57: pl_move21 */
const Sint32 pl1e_nml_57[] = {
	CG_FRAME(     3,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl1e_sp00 */
const Sint32 pl1e_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   186, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 4: pl1e_sp10 (4 + atck_level) */
const Sint32 pl1e_own_04[] = {
	CG_FRAME(     5,          0,    0,    0,   492, 0x3019,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   496,     -1,  54,   31,   2,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
};

const Sint32 pl1e_own_05[] = {
	CG_FRAME(     5,          0,    0,    0,   492, 0x3019,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   496,     -1,  54,   58,   2,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
};

const Sint32 pl1e_own_06[] = {
	CG_FRAME(     5,          0,    0,    0,   492, 0x3019,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   496,     -1,  54,   32,   2,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
};

/* own 7: pl1e_sp12 (7 + atck_level) */
const Sint32 pl1e_own_07[] = {
	CG_FRAME(     7,          0,    0,    0,   495,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_07 ),
};

/* own 12: pl1e_sp30 (12 + atck_level) */
const Sint32 pl1e_own_12[] = {
	CG_FRAME(     5,          0,    0,    0,   462, 0x301b,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   466,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_12_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_12_loop ),
};

/* own 10: pl1e_sp20 */
const Sint32 pl1e_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   536, 0x301f,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   536,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_10_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_10_loop ),
};

/* own 11: pl1e_sp25 */
const Sint32 pl1e_own_11[] = {
	CG_FRAME(     5,          0,    0,    0,   541, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,   542, 0x3020,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    14,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

/* own 15: pl1e_sp40 (15 + atck_level) */
const Sint32 pl1e_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,   492, 0x301a,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   461,     -1,  53,   33,   2,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_NEXT( pl1e_own_15_loop ),
};

const Sint32 pl1e_own_16[] = {
	CG_FRAME(     3,          0,    0,    0,   492, 0x301a,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   461,     -1,  53,   59,   2,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_NEXT( pl1e_own_16_loop ),
};

const Sint32 pl1e_own_17[] = {
	CG_FRAME(     3,          0,    0,    0,   492, 0x301a,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460, 0x3028,   2,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   461,     -1,  53,   34,   2,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_NEXT( pl1e_own_17_loop ),
};

/* own 18: pl1e_sp42 */
const Sint32 pl1e_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   129,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_18 ),
};

/* own 19: pl1e_sp43 */
const Sint32 pl1e_own_19[] = {
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   494,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_19 ),
};

const Sint32 pl1e_own_20[] = {
	CG_FRAME(     2,          0,    0,    0,   129,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   120,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_20 ),
};

/* own 39: pl1e_sp80 */
const Sint32 pl1e_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   129,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   121,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_39 ),
};

/* own 40: pl1e_sp81 */
const Sint32 pl1e_own_40[] = {
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   494,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_40 ),
};

/* own 21: pl1e_sp50 (21 + atck_level) */
const Sint32 pl1e_own_21[] = {
	CG_FRAME(     5,          0,    0,    0,   462, 0x301c,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   463,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   464,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   465,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   466,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_21_loop[] = {
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_21_loop ),
};

/* own 41: pl1e_sp90 */
const Sint32 pl1e_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   462,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   463, 0x301d,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   464,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   465,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   466,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_41 ),
};

/* own 42: pl1e_spa0 (42 + atck_level) */
const Sint32 pl1e_own_42[] = {
	CG_FRAME(     5,          0,    0,    0,   505, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   507,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   508,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  58,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   510,     -1,  58,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   24,    4,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   12,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   12,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_43[] = {
	CG_FRAME(     5,          0,    0,    0,   505, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   507,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    1,   508,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   509,     -1,  58,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    2,   510,     -1,  58,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   24,    4,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   12,    2,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   12,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_44[] = {
	CG_FRAME(     5,          0,    0,    0,   505, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   507,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    1,   508,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   509,     -1,  58,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    2,   510,     -1,  58,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   24,    4,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   12,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   12,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 45: pl1e_spa1 (45 + atck_level) */
const Sint32 pl1e_own_45[] = {
	CG_FRAME(     2,          0,   14,    0,   521, 0x3009,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   522, 0x1053,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   524,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   525,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  60,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   528,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 48: pl1e_spb1 */
const Sint32 pl1e_own_48[] = {
	CG_FRAME(     4,          0,    0,    2,   470,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   471,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   471,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_48_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   471,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_48_loop ),
};

/* own 49: pl1e_spb2 (49 + atck_level) */
const Sint32 pl1e_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   69,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

const Sint32 pl1e_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   70,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

const Sint32 pl1e_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   71,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

/* own 52: pl1e_spb6 (52 + atck_level) */
const Sint32 pl1e_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   506, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   507, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   508,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   509,     -1,  58,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   510,     -1,  58,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   515, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   517,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   518,     -1,  58,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   519,     -1,  58,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   520,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   515, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   517,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   518,     -1,  58,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   519,     -1,  58,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    4,    1,   520,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   506, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   507, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   508,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   509,     -1,  58,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   510,     -1,  58,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_53_loop[] = {
	CG_FRAME(     2,          0,    6,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   515, 0x1053,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   517,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   518,     -1,  58,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   519,     -1,  58,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    6,    1,   520,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_53_loop ),
};

/* own 55: pl1e_spb7 (55 + atck_level) */
const Sint32 pl1e_own_55[] = {
	CG_FRAME(     6,          0,    0,    0,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   24,    0,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   12,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_56[] = {
	CG_FRAME(     2,          0,    4,    0,   521,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   522,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   523, 0x301c,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   524, 0x1053,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   525,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   526,     -1,  60,   76,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_57[] = {
	CG_FRAME(     2,          0,    4,    0,   521,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   522,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   523, 0x301c,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   524, 0x1053,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   525,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   526,     -1,  60,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 58: pl1e_spb9 (58 + atck_level) */
const Sint32 pl1e_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   462,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   465,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   466,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_58_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_58_loop ),
};

/* own 24: pl1e_sp60, pl1e_sp63, pl1e_spb0 */
const Sint32 pl1e_own_24[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   126,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_24 ),
};

/* own 25: pl1e_sp61 */
const Sint32 pl1e_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 26: pl1e_sp62, pl1e_sp66 */
const Sint32 pl1e_own_26[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   471,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_26 ),
};

/* own 27: pl1e_sp64 */
const Sint32 pl1e_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   494,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_27 ),
};

/* own 28: pl1e_sp63 */
const Sint32 pl1e_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473, 0x1126,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   474,     -1,  49,   35,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,  49,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   476,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   472,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 29: pl1e_sp63 */
const Sint32 pl1e_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x1227,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  50,   36,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  50,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   480,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   472,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl1e_sp63 */
const Sint32 pl1e_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,   501, 0x1328,  48,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_30_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  48,   60,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  50,   61,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,  50,   61,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  50,   62,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  48,   62,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  48,   63,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,  48,   63,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   501, 0x1028,  48,   60,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_30_loop ),
};

/* own 31: pl1e_sp63 */
const Sint32 pl1e_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   481, 0x1123,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  51,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   483,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   481,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 32: pl1e_sp63 */
const Sint32 pl1e_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   531, 0x1224,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,  51,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   533,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   531,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl1e_sp70 (33 + atck_level) */
const Sint32 pl1e_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   38,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

const Sint32 pl1e_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   65,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

const Sint32 pl1e_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   484,     -1,  52,   39,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
};

/* own 36: pl1e_sp71 (36 + atck_level), pl1e_spb3 (36 + atck_level) */
const Sint32 pl1e_own_36[] = {
	CG_FRAME(     8,          0,    0,    0,   452,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   453,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   452,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_36 ),
};

/* own 61: pl1e_spc0 */
const Sint32 pl1e_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   505, 0x300a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506, 0x1053,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   507,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   509,     -1,  58,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   510,     -1,  58,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    2,   511,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    2,   511,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     5,          0,   24,    4,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   12,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   12,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl1e_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   408,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x1227,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  62,   83,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  62,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,  62,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl1e_nml_72[] = {
	CG_FRAME(     2,          0,    0,    0,   336,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   339,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340, 0x1325,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  66,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,  67,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl1e_ef_tbl[] = {
	pl1e_ef_00, pl1e_ef_01, pl1e_ef_02, pl1e_ef_03, pl1e_ef_03, pl1e_ef_05,
	pl1e_ef_06, pl1e_ef_07, pl1e_ef_08, pl1e_ef_09, pl1e_ef_10, pl1e_ef_11,
	pl1e_ef_12, pl1e_ef_13, pl1e_ef_14, pl1e_ef_15, pl1e_ef_16, pl1e_ef_17,
	pl1e_ef_18, pl1e_ef_19, pl1e_ef_20, pl1e_ef_21, pl1e_ef_22, pl1e_ef_23,
	pl1e_ef_24, pl1e_ef_25, pl1e_ef_26, pl1e_ef_27, 0,
};

const Sint32 pl1e_ef_19[] = {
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
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1e_ef_20[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1e_ef_21[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    0,   0,     0,  61,     0,  -1,      255,     1,      0,    0,     0 ),
	0xffff003e,
	0x00000001,
	0xffff003f,
	0x000052e0,
};

const Sint32 pl1e_ef_22[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1e_ef_23[] = {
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
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1e_ef_24[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1e_ef_01[] = {
	CG_EF_FRAME(     4,          0,    0,    1,     0,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     1,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     2,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     3,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     4,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     5,     -1 ),
};

const Sint32 pl1e_ef_01_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    21,     -1 ),
	CG_NEXT( pl1e_ef_01_loop ),
};

const Sint32 pl1e_ef_00[] = {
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
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    37,     -1 ),
	CG_NEXT( pl1e_ef_00 ),
};

const Sint32 pl1e_ef_02[] = {
	CG_EF_FRAME(     5,          0,    0,    1,    38,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    1,    39,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    1,    40,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    1,    41,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    1,    42,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    1,    43,     -1 ),
	CG_EF_FRAME(     5,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl1e_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   560,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   561, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   554,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   555,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   556,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   557,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   558,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   559,     -1 ),
	CG_NEXT( pl1e_ef_03 ),
};

const Sint32 pl1e_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   554,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   555,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   556,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   557,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   558,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   559,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   560,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   561, 0x302a ),
	CG_NEXT( pl1e_ef_05 ),
};

const Sint32 pl1e_ef_06[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   568,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   569, 0x302a ),
	CG_EF_FRAME(     1,          0,    0,    0,   562,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   563,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   564,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   565,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   566,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   567,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   568,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   569, 0x302a ),
	CG_EF_FRAME(     1,          0,    0,    0,   562,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   563,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   564,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   565,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   566,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   567,     -1 ),
};

const Sint32 pl1e_ef_06_loop[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   568,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   569, 0x302a ),
	CG_EF_FRAME(     3,          0,    0,    0,   562,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   563,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   564,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   565,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   566,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   567,     -1 ),
	CG_NEXT( pl1e_ef_06_loop ),
};

const Sint32 pl1e_ef_07[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   570,     -1 ),
	CG_EF_FRAME(     4,          0,    1,    0,   571,     -1 ),
	CG_EF_FRAME(     4,          0,    2,    0,   572,     -1 ),
	CG_EF_FRAME(     4,          0,    3,    0,   573,     -1 ),
	CG_EF_FRAME(     4,          0,    4,    0,   574,     -1 ),
	CG_EF_FRAME(     4,          0,    5,    0,   575,     -1 ),
	CG_EF_FRAME(     4,          0,    6,    0,   576,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    7,    0,   577, 0x302a ),
	CG_NEXT( pl1e_ef_07 ),
};

const Sint32 pl1e_ef_08[] = {
	CG_EF_FRAME(    10,          0,    0,    0,   578,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   579,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   580,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   581,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   582,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   583,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   584,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   584,     -1 ),
	CG_NEXT( pl1e_ef_08 ),
};

const Sint32 pl1e_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   585,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   586,     -1 ),
	CG_NEXT( pl1e_ef_09 ),
};

const Sint32 pl1e_ef_10[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   587,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   588,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   589,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   590,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   591,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   592,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   593,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   594, 0x302a ),
	CG_NEXT( pl1e_ef_10 ),
};

const Sint32 pl1e_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   595,     -1 ),
};

const Sint32 pl1e_ef_12[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   612,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   613, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   614,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   615,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   616,     -1 ),
};

const Sint32 pl1e_ef_16[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   615,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   614, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   613,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   612,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   612,     -1 ),
};

const Sint32 pl1e_ef_17[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   615,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   614,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   613, 0x302a ),
	CG_EF_FRAME(    12,          0,    0,    0,   612,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   613,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   614,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   615,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   616,     -1 ),
};

const Sint32 pl1e_ef_13[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   617,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   618,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   619,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   620,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   618,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   619,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   620,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   620,     -1 ),
};

const Sint32 pl1e_ef_18[] = {
	CG_FRAME(     6,          0,    0,    0,   617,     -1,   6,    0,   0,     0, 106,     2,  42,       48,     6,      0,    0,     0 ),
	CG_FRAME(   107,          2,   -1,   -1,    24, 0x0000, 108,    2, 255,    -1,   9,     0,   0,        0,   106,      2,  255,   255 ),
	CG_EF_FRAME(     7,          0,    0,    0,   617,     -1 ),
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   617,     -1 ),
};

const Sint32 pl1e_ef_14[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   621,     -1 ),
	CG_EF_FRAME(    14,          0,    0,    0,   622,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   623, 0x302b ),
	CG_EF_FRAME(     4,          0,    0,    0,   624,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   625,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   624,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   625,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   623,     -1 ),
	CG_EF_FRAME(    16,          0,    0,    0,   622,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   621,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   616,     -1 ),
};

const Sint32 pl1e_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   568,     -1 ),
};

const Sint32 pl1e_ef_25[] = {
	CG_FRAME(    36,          0,    0,    0,   221,     -1,   6,    0,   0,     0, 222,     0,  -1,      255,     6,      0,    0,     0 ),
	CG_FRAME(   -33,          0,   -1,   -1,     6, 0x0000, 224,    0, 255,    -1,  60,     0,   0,        0,   224,      0,  255,   255 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   6,    0,   0,     0, 229,     0,  -1,      255,     6,      0,    0,     0 ),
	CG_FRAME(   -26,          0,   -1,   -1,     6, 0x0100, 231,    0,  54,    20,   6,     0,   0,        1,   232,      0,  255,   255 ),
	CG_FRAME(     6,          0,    0,    1,   233,     -1,   6,    0,   0,     1, 234,     0,  55,       20,     6,      0,    0,     1 ),
	0xffff00eb,
	0x01008006,
	0xffff00ec,
	0x00005970,
};

const Sint32 pl1e_ef_26[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   243, 0x1436 ),
	CG_EF_FRAME(     6,          0,    0,    0,   244,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   245,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   246, 0x1437 ),
	CG_EF_FRAME(     6,          0,    0,    0,   247,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   248,     -1 ),
	CG_NEXT( pl1e_ef_26 ),
};

const Sint32 pl1e_ef_27[] = {
	CG_FRAME(     6,          0,    0,    0,   249, 0x143e,   6,    0,  48,     1, 250,     0,  -1,      255,     6,      0,    0,     1 ),
	CG_FRAME(    -5,          0,   -1,   -1,     6, 0x0000, 252,    0,  50,    20,   6,     0,   0,        0,   253,      0,  255,   255 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   6,    0,   0,     0, 255,     0,  -1,      255,    18,      0,    0,     0 ),
	CG_FRAME(     0,          1,   -1,   -1,     6, 0x0200,   1,    1, 255,    -1,   6,     0,   0,        0,     1,      1,  255,   255 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   6,    0,   0,     0,   3,     1,  -1,      255,     6,      0,    0,     0 ),
	CG_FRAME(     4,          1,   -1,   -1,     6, 0x0000,   5,    1, 255,    -1,   6,     0,   0,        0,    13,      1,  255,   255 ),
	CG_FRAME(     6,          0,    0,    0,   270,     -1,   6,   64,   0,     0,   5,     1,  -1,      255,     4,      0,    0,     0 ),
	CG_FRAME(    48,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    49,          2,   42,   48,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    42,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    43,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    44,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    45,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    46,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,     4,    128,    0,     0 ),
	CG_FRAME(    47,          2,   -1,   -1,     1, 0x0001,   0,    0,   0,     0,   0,     0,   0,        0,    96,     90,    0,     0 ),
};

const Sint32 pl1e_ef_27_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   561, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_ef_27_loop ),
};

const Sint32 pl1e_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   567,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_unused_00 ),
};

const Sint32 pl1e_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   577, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_unused_01 ),
};

const Sint32 pl1e_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(    10,          0,    0,    0,   578,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   579,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   580,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   581,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   582,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   583,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_unused_02 ),
};

const Sint32 pl1e_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   585,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   586,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_unused_03 ),
};

const Sint32 pl1e_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   587,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   594, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_unused_04 ),
};

const Sint32 pl1e_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     4,  FRAME_END,    0,    0,   595,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_07[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   613,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   612,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   613,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   614,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   615,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_08[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   620,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_09[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    0,   621,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   622,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623, 0x302b,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   622,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   621,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_10[] = {	/* nothing reaches it */
	CG_FRAME(     4,  FRAME_END,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_11[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   616,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   612,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_12[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    0,   617,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   618, 0x302a,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   619,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   620,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   618,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   617,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   617,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl1e_shot_tbl[] = {
	pl1e_shot_00, pl1e_shot_01, pl1e_shot_02, pl1e_shot_02, pl1e_shot_04, pl1e_shot_04,
	pl1e_shot_04, pl1e_shot_07, pl1e_shot_07, pl1e_shot_07, pl1e_shot_10, pl1e_shot_11,
	pl1e_shot_12, pl1e_shot_13, pl1e_shot_14, pl1e_shot_15, 0,
};

const Sint32 pl1e_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   596,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   597,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   598,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   599,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   600,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   601,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   602,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   604,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   605,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   606,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   607,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   608,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   610,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   611,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_00_loop ),
};

const Sint32 pl1e_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   596,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   597,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   598,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   599,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   600,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   601,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   602,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   604,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   605,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   606,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   607,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   608,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   610,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   611,     -1,   1,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_01_loop ),
};

const Sint32 pl1e_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   596,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   597,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   598,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   599,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   600,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   601,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   602,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   604,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   605,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   606,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   607,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   608,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   610,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   611,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_02_loop ),
};

const Sint32 pl1e_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    3,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    4,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_04_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1,   1,    1,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_04_loop ),
};

const Sint32 pl1e_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_12[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_12 ),
};

const Sint32 pl1e_shot_13[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_13 ),
};

const Sint32 pl1e_shot_14[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_14 ),
};

const Sint32 pl1e_shot_15[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   2,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_15 ),
};

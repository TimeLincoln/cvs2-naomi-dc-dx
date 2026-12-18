/* Zangief (fighter 04): the animations, PL04_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl04_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl04_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl04.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl04_GROUP_tbl     a group's animations
   pl04_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl04_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl04_shot_NN, pl04_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl04_unused_NN     frames that nothing reaches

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

extern const Sint32 pl04_nml_00[], pl04_nml_01[], pl04_nml_02[], pl04_nml_03[], pl04_nml_04[], pl04_nml_05[],
	pl04_nml_06[], pl04_nml_06_loop[], pl04_nml_07[], pl04_nml_08[], pl04_nml_09[], pl04_nml_09_loop[],
	pl04_nml_10[], pl04_nml_11[], pl04_nml_12[], pl04_nml_12_loop[], pl04_nml_13[], pl04_nml_14[],
	pl04_nml_15[], pl04_nml_15_loop[], pl04_nml_16[], pl04_nml_16_loop[], pl04_nml_17[], pl04_nml_17_loop[],
	pl04_nml_18[], pl04_nml_51[], pl04_nml_19[], pl04_nml_19_loop[], pl04_nml_20[], pl04_nml_20_loop[],
	pl04_nml_21[], pl04_nml_22[], pl04_nml_23[], pl04_nml_23_loop[], pl04_nml_24[], pl04_nml_25[],
	pl04_nml_26[], pl04_nml_26_loop[], pl04_nml_27[], pl04_nml_28[], pl04_nml_29[], pl04_nml_29_loop[],
	pl04_nml_64[], pl04_nml_65[], pl04_nml_66[], pl04_nml_69[], pl04_nml_70[], pl04_nml_67[], pl04_nml_68[],
	pl04_dm_30[], pl04_dm_31[], pl04_nml_30[], pl04_nml_31[], pl04_nml_62[], pl04_nml_62_loop[], pl04_nml_32[],
	pl04_nml_34[], pl04_nml_37[], pl04_nml_38[], pl04_nml_33[], pl04_nml_35[], pl04_nml_39[],
	pl04_nml_39_loop[], pl04_nml_40[], pl04_nml_36[], pl04_nml_36_loop[], pl04_nml_80[], pl04_nml_81[],
	pl04_nml_81_loop[], pl04_nml_44[], pl04_nml_44_loop[], pl04_nml_45[], pl04_nml_45_loop[], pl04_nml_46[],
	pl04_nml_46_loop[], pl04_nml_47[], pl04_nml_47_loop[], pl04_nml_48[], pl04_nml_48_loop[], pl04_nml_42[],
	pl04_nml_42_loop[], pl04_own_00[], pl04_own_00_loop[], pl04_own_01[], pl04_unused_00[], pl04_dm_00[],
	pl04_dm_01[], pl04_dm_01_loop[], pl04_dm_02[], pl04_dm_02_loop[], pl04_dm_03[], pl04_dm_03_loop[],
	pl04_dm_04[], pl04_dm_04_loop[], pl04_dm_05[], pl04_dm_05_loop[], pl04_dm_06[], pl04_dm_06_loop[],
	pl04_dm_07[], pl04_dm_07_loop[], pl04_dm_08[], pl04_dm_08_loop[], pl04_dm_09[], pl04_dm_09_loop[],
	pl04_dm_34[], pl04_dm_19[], pl04_dm_20[], pl04_dm_21[], pl04_dm_22[], pl04_dm_27[], pl04_dm_32[],
	pl04_dm_33[], pl04_dm_33_loop[], pl04_nml_61[], pl04_nml_52[], pl04_dm_44[], pl04_dm_35[], pl04_dm_45[],
	pl04_dm_46[], pl04_dm_23[], pl04_dm_23_loop[], pl04_dm_36[], pl04_dm_37[], pl04_dm_39[], pl04_dm_41[],
	pl04_dm_42[], pl04_dm_24[], pl04_dm_24_loop[], pl04_dm_26[], pl04_dm_25[], pl04_dm_25_loop[], pl04_dm_47[],
	pl04_dm_47_loop[], pl04_dm_48[], pl04_dm_48_loop[], pl04_atck_00[], pl04_atck_02[], pl04_atck_04[],
	pl04_atck_06[], pl04_atck_08[], pl04_atck_10[], pl04_atck_12[], pl04_atck_13[], pl04_atck_14[],
	pl04_atck_15[], pl04_atck_16[], pl04_atck_17[], pl04_atck_34[], pl04_atck_35[], pl04_atck_18[],
	pl04_atck_19[], pl04_atck_20[], pl04_atck_24[], pl04_atck_25[], pl04_atck_26[], pl04_atck_21[],
	pl04_atck_22[], pl04_atck_37[], pl04_atck_23[], pl04_atck_23_loop[], pl04_atck_27[], pl04_atck_28[],
	pl04_atck_29[], pl04_atck_31[], pl04_atck_32[], pl04_atck_33[], pl04_own_54[], pl04_atck_36[],
	pl04_atck_30[], pl04_own_61[], pl04_own_62[], pl04_own_55[], pl04_atck_39[], pl04_atck_38[], pl04_nml_71[],
	pl04_nml_72[], pl04_own_11[], pl04_own_12[], pl04_own_63[], pl04_own_48[], pl04_own_08[], pl04_own_09[],
	pl04_own_10[], pl04_own_56[], pl04_own_46[], pl04_own_46_loop[], pl04_own_47[], pl04_own_50[],
	pl04_own_50_loop[], pl04_own_51[], pl04_own_45[], pl04_own_02[], pl04_own_03[], pl04_own_04[],
	pl04_own_05[], pl04_own_05_loop[], pl04_own_06[], pl04_own_07[], pl04_own_52[], pl04_own_53[],
	pl04_own_35[], pl04_own_36[], pl04_own_37[], pl04_own_38[], pl04_own_39[], pl04_own_42[], pl04_own_28[],
	pl04_own_29[], pl04_own_30[], pl04_own_31[], pl04_own_32[], pl04_own_33[], pl04_own_34[], pl04_own_13[],
	pl04_own_14[], pl04_own_14_loop[], pl04_own_15[], pl04_own_15_loop[], pl04_own_16[], pl04_own_17[],
	pl04_own_17_loop[], pl04_own_18[], pl04_own_18_loop[], pl04_own_19[], pl04_own_19_loop[], pl04_own_22[],
	pl04_own_22_loop[], pl04_own_20[], pl04_own_20_loop[], pl04_own_23[], pl04_own_23_loop[], pl04_own_24[],
	pl04_own_24_loop[], pl04_own_25[], pl04_own_26[], pl04_own_27[], pl04_own_21[], pl04_own_44[],
	pl04_own_44_loop[], pl04_own_49[], pl04_nml_54[], pl04_nml_55[], pl04_nml_56[], pl04_nml_58[],
	pl04_own_59[], pl04_own_60[], pl04_shot_00[], pl04_shot_01[], pl04_shot_02[], pl04_ef_00[], pl04_ef_01[],
	pl04_ef_02[], pl04_ef_03[], pl04_ef_04[], pl04_ef_05[], pl04_ef_06[], pl04_ef_07[], pl04_ef_08[];
extern const Sint32 *const pl04_unk_04[], *const pl04_nml_tbl[], *const pl04_atck_tbl[], *const pl04_own_tbl[],
	*const pl04_dm_tbl[], *const pl04_shot_tbl[], *const pl04_ef_tbl[];
extern const Sint32 *const *const pl04_grp_tbl[];
extern const void *const pl04_char_head[];

const void *const pl04_char_head[] = {
	pl04_grp_tbl, pl04_unk_04, pl04_shot_tbl, pl04_ef_tbl,
};

const Sint32 *const pl04_unk_04[] = {
	pl04_own_46, pl04_own_50, pl04_own_45, pl04_own_05, pl04_own_06, pl04_own_31,
	pl04_own_32, pl04_own_33, pl04_own_28, pl04_own_29, pl04_own_13, pl04_own_14,
	pl04_own_15, pl04_own_16, pl04_own_17, pl04_own_18, pl04_own_36, pl04_own_39,
	pl04_own_18, pl04_own_42, pl04_own_29, pl04_own_44, 0,
};

const Sint32 *const *const pl04_grp_tbl[] = {
	pl04_nml_tbl, pl04_dm_tbl, pl04_own_tbl, pl04_atck_tbl, pl04_nml_tbl, pl04_dm_tbl,
	pl04_own_tbl, pl04_atck_tbl, pl04_nml_tbl, pl04_dm_tbl, pl04_own_tbl, pl04_atck_tbl,
};

const Sint32 *const pl04_nml_tbl[] = {
	pl04_nml_00, pl04_nml_01, pl04_nml_02, pl04_nml_03, pl04_nml_04, pl04_nml_05,
	pl04_nml_06, pl04_nml_07, pl04_nml_08, pl04_nml_09, pl04_nml_10, pl04_nml_11,
	pl04_nml_12, pl04_nml_13, pl04_nml_14, pl04_nml_15, pl04_nml_16, pl04_nml_17,
	pl04_nml_18, pl04_nml_19, pl04_nml_20, pl04_nml_21, pl04_nml_22, pl04_nml_23,
	pl04_nml_24, pl04_nml_25, pl04_nml_26, pl04_nml_27, pl04_nml_28, pl04_nml_29,
	pl04_nml_30, pl04_nml_31, pl04_nml_32, pl04_nml_33, pl04_nml_34, pl04_nml_35,
	pl04_nml_36, pl04_nml_37, pl04_nml_38, pl04_nml_39, pl04_nml_40, pl04_nml_02,
	pl04_nml_42, pl04_nml_42, pl04_nml_44, pl04_nml_45, pl04_nml_46, pl04_nml_47,
	pl04_nml_48, pl04_nml_45, pl04_nml_00, pl04_nml_51, pl04_nml_52, pl04_nml_52,
	pl04_nml_54, pl04_nml_55, pl04_nml_56, pl04_nml_56, pl04_nml_58, pl04_nml_58,
	pl04_nml_00, pl04_nml_61, pl04_nml_62, pl04_nml_00, pl04_nml_64, pl04_nml_65,
	pl04_nml_66, pl04_nml_67, pl04_nml_68, pl04_nml_69, pl04_nml_70, pl04_nml_71,
	pl04_nml_72, pl04_nml_00, pl04_nml_00, pl04_nml_00, pl04_nml_00, pl04_nml_00,
	pl04_nml_00, pl04_nml_00, pl04_nml_80, pl04_nml_81, 0,
};

const Sint32 *const pl04_atck_tbl[] = {
	pl04_atck_00, pl04_atck_00, pl04_atck_02, pl04_atck_02, pl04_atck_04, pl04_atck_04,
	pl04_atck_06, pl04_atck_06, pl04_atck_08, pl04_atck_08, pl04_atck_10, pl04_atck_10,
	pl04_atck_12, pl04_atck_13, pl04_atck_14, pl04_atck_15, pl04_atck_16, pl04_atck_17,
	pl04_atck_18, pl04_atck_19, pl04_atck_20, pl04_atck_21, pl04_atck_22, pl04_atck_23,
	pl04_atck_24, pl04_atck_25, pl04_atck_26, pl04_atck_27, pl04_atck_28, pl04_atck_29,
	pl04_atck_30, pl04_atck_31, pl04_atck_32, pl04_atck_33, pl04_atck_34, pl04_atck_35,
	pl04_atck_36, pl04_atck_37, pl04_atck_38, pl04_atck_39, 0,
};

const Sint32 *const pl04_own_tbl[] = {
	pl04_own_00, pl04_own_01, pl04_own_02, pl04_own_03, pl04_own_04, pl04_own_05,
	pl04_own_06, pl04_own_07, pl04_own_08, pl04_own_09, pl04_own_10, pl04_own_11,
	pl04_own_12, pl04_own_13, pl04_own_14, pl04_own_15, pl04_own_16, pl04_own_17,
	pl04_own_18, pl04_own_19, pl04_own_20, pl04_own_21, pl04_own_22, pl04_own_23,
	pl04_own_24, pl04_own_25, pl04_own_26, pl04_own_27, pl04_own_28, pl04_own_29,
	pl04_own_30, pl04_own_31, pl04_own_32, pl04_own_33, pl04_own_34, pl04_own_35,
	pl04_own_36, pl04_own_37, pl04_own_38, pl04_own_39, pl04_own_18, pl04_own_19,
	pl04_own_42, pl04_own_29, pl04_own_44, pl04_own_45, pl04_own_46, pl04_own_47,
	pl04_own_48, pl04_own_49, pl04_own_50, pl04_own_51, pl04_own_52, pl04_own_53,
	pl04_own_54, pl04_own_55, pl04_own_56, pl04_nml_58, pl04_nml_58, pl04_own_59,
	pl04_own_60, pl04_own_61, pl04_own_62, pl04_own_63, 0,
};

const Sint32 *const pl04_dm_tbl[] = {
	pl04_dm_00, pl04_dm_01, pl04_dm_02, pl04_dm_03, pl04_dm_04, pl04_dm_05,
	pl04_dm_06, pl04_dm_07, pl04_dm_08, pl04_dm_09, pl04_nml_21, pl04_nml_22,
	pl04_nml_23, pl04_nml_24, pl04_nml_25, pl04_nml_26, pl04_nml_27, pl04_nml_28,
	pl04_nml_29, pl04_dm_19, pl04_dm_20, pl04_dm_21, pl04_dm_22, pl04_dm_23,
	pl04_dm_24, pl04_dm_25, pl04_dm_26, pl04_dm_27, pl04_dm_19, pl04_dm_21,
	pl04_dm_30, pl04_dm_31, pl04_dm_32, pl04_dm_33, pl04_dm_34, pl04_dm_35,
	pl04_dm_36, pl04_dm_37, pl04_dm_37, pl04_dm_39, pl04_dm_39, pl04_dm_41,
	pl04_dm_42, pl04_nml_52, pl04_dm_44, pl04_dm_45, pl04_dm_46, pl04_dm_47,
	pl04_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl04_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl04_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl04_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl04_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    49,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl04_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl04_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    47,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl04_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    47,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl04_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_11[] = {
	CG_FRAME(     1,          0,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_12[] = {
	CG_FRAME(     1,          0,    0,    2,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl04_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    80,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl04_nml_16[] = {
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl04_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl04_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl04_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl04_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_19_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl04_nml_20[] = {
	CG_FRAME(     8,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_20_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl04_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl04_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl04_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl04_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl04_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    95,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl04_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    95,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl04_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   218,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl04_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   218,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   217,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_29_loop ),
};

const Sint32 pl04_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   216,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   215,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl04_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl04_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl04_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,    88,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    88,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    88,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl04_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   219,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   219,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   219,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_30[] = {
	CG_FRAME(     4,          0,    0,    1,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   130,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   132,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   133,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   134,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   135,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   136,     -1,  12,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl04_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   198,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   200,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_31 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl04_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   128,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   134,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   135,     -1, 115,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_31[] = {
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   128,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_31 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl04_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   448,     -1, 116,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1, 116,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1, 116,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   129,     -1, 116,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   128,     -1, 116,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl04_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl04_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl04_nml_37[] = {
	CG_FRAME(     4,          0,    0,    0,   103,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   104, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   105,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   108, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   109,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   110,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl04_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   102,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   102,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 33: ty01_app01, read1a, pl_bdash_set */
const Sint32 pl04_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: ty01_app02, rate_dash2 */
const Sint32 pl04_nml_35[] = {
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl04_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl04_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 36: type00_app */
const Sint32 pl04_nml_36[] = {
	CG_FRAME(    12,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   149, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_36_loop ),
};

/* nml 80: ty01_app00 */
const Sint32 pl04_nml_80[] = {
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_80 ),
};

/* nml 81: ty02_app00 */
const Sint32 pl04_nml_81[] = {
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364, 0x3018,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   365,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_81_loop[] = {
	CG_FRAME(     2,          0,    1,    2,   366, 0x1022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    2,   367,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   368,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   369, 0x1022,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   370,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    2,   371,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_81_loop ),
};

const Sint32 pl04_nml_44[] = {
	CG_FRAME(     7,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_44_loop ),
};

const Sint32 pl04_nml_45[] = {
	CG_FRAME(     7,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_45_loop ),
};

const Sint32 pl04_nml_46[] = {
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_46_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_46_loop ),
};

const Sint32 pl04_nml_47[] = {
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_47_loop ),
};

const Sint32 pl04_nml_48[] = {
	CG_FRAME(     6,          0,    1,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   190,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   191,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_48_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_48_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl04_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_42_loop ),
};

/* own 0: ty02_app02, pl04_sp00 */
const Sint32 pl04_own_00[] = {
	CG_FRAME(     6,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_00_loop ),
};

/* own 1: ty02_app03, pl04_sp01 */
const Sint32 pl04_own_01[] = {
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_unused_00 ),
};

const Sint32 pl04_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   445,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   447,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   448,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_00 ),
};

const Sint32 pl04_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_01_loop ),
};

/* dm 2: ty02_app01 */
const Sint32 pl04_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl04_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_03_loop ),
};

const Sint32 pl04_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_04_loop ),
};

const Sint32 pl04_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl04_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_06_loop ),
};

const Sint32 pl04_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_07_loop ),
};

const Sint32 pl04_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   436,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_08_loop ),
};

const Sint32 pl04_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   438,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   437,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_09_loop ),
};

const Sint32 pl04_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl04_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   444,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl04_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl04_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   449,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl04_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   450,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl04_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   451,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl04_dm_27 ),
};

const Sint32 pl04_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   434,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl04_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl04_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl04_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   211,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   221,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl04_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl04_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl04_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   497,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   498,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   439,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   440,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   450,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_27 ),
};

const Sint32 pl04_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   441,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_23_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl04_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   443,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl04_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   444,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl04_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl04_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl04_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl04_dm_42 ),
};

const Sint32 pl04_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   444,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   273,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl04_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl04_dm_25[] = {
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    85,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl04_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   464, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   465,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   470, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   471,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl04_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   464, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   465,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   470, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   471,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_48_loop ),
};

const Sint32 pl04_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   222, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  97,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,  44,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   225,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   280,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282, 0x1221,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   283,     -1,  45,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   285,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   229,     -1,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1322,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  46,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  46,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   233,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   235,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x1123,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,  48,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_08[] = {
	CG_FRAME(     5,          0,    0,    0,   235,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   287, 0x1224, 100,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   288,     -1,  50,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   239,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241, 0x1325,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,  52,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,  96,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244, 0x1433,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   245,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    84,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    85,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   246, 0x1120, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   248,     -1,  56,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   247,     -1,  56,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   246,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   246,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291, 0x1221, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,  80,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   293,     -1,  71,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   254,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     1,  FRAME_END,    0,    0,   254,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     1,  FRAME_END,    0,    0,   254,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl04_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   249,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251, 0x1322, 103,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,  69,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   253,     -1,  69,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   254,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1123,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,  59,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414, 0x1224,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  62,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  62,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   417,     -1,  62,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418, 0x1325,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  75,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   420,     -1,  75,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_34[] = {
	CG_FRAME(     2,          1,    0,    0,   257,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255, 0x1224,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  59,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   255,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_35[] = {
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255, 0x1325,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  59,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   255,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1120,  21,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   261,     -1,  22,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,  22,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  22,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1,  21,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  21,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1221,  34,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  23,   14,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   297,     -1,  21,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  21,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1,  21,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   262,     -1,  21,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,  21,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264, 0x1322,  35,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   265,     -1,  32,   15,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,  32,   15,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1,  21,    0,   3,    23,   0,     0,   0,        0,    19,      0,    0,     0 ),
};

const Sint32 pl04_atck_24[] = {
	CG_FRAME(     3,          0,    0,    0,   258,     -1,  21,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1120,  36,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   261,     -1,  25,   16,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,  25,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  25,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1,  21,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_25[] = {
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  21,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1221,  37,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  26,   17,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   297,     -1,  21,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  21,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1,  21,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   276,     -1,  21,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,  64,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1322,  65,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279,     -1,  65,   18,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   276,     -1,  21,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   267,     -1,  21,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268, 0x1123,  38,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   269,     -1,  24,   19,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   268,     -1,  24,    0,   3,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   267,     -1,  21,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_22[] = {
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  21,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300, 0x1224,  39,    0,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   301,     -1,  28,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   300,     -1,  21,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_37[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   270, 0x1123,  21,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   271,     -1, 113,  115,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_atck_23_loop ),
};

const Sint32 pl04_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   270, 0x1325,  21,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   271,     -1,  72,   21,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_23_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   272,     -1,  73,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,  21,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,  21,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_27[] = {
	CG_FRAME(     4,          0,    0,    0,   267,     -1,  21,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268, 0x1123,  40,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   269,     -1,  27,   22,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   268,     -1,  40,    0,   3,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   267,     -1,  21,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_28[] = {
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  21,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300, 0x1224,  41,    0,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   301,     -1,  29,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   300,     -1,  21,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   270, 0x1325,  21,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   271,     -1,  72,   24,   0,    47,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   272,     -1,  73,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,  21,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,  21,    0,   3,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276, 0x1322,  21,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   305,     -1,  66,   25,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_32[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,  21,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303, 0x1123,  42,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   304,     -1,  30,   26,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_33[] = {
	CG_FRAME(     2,          0,    0,    0,    70,     -1,  21,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,  21,    0,   0,    46,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303, 0x1224,  43,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   304,     -1,  31,   27,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_54[] = {
	CG_FRAME(     8,          0,    0,    0,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_36[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423, 0x1221,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   424,     -1,  84,   29,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,   4,   29,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423, 0x1322,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   424,     -1,  85,   30,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,  21,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423, 0x1221,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   424,     -1,  84,   29,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,   4,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_62[] = {
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424, 0x1322,  85,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  85,   30,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,  21,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_39[] = {
	CG_FRAME(     4,          0,    0,    1,    73,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    46,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423, 0x1221,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   424,     -1,  85,   61,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,  21,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_38[] = {
	CG_FRAME(     4,          0,    0,    1,    73,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    46,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   422,     -1,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423, 0x1322,  21,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   424,     -1,  85,   60,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   425,     -1,  21,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl04_nml_71[] = {
	CG_FRAME(     1,          0,    0,    0,   280,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   281,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282, 0x1221,  98,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  45,  118,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl04_nml_72[] = {
	CG_FRAME(     5,          0,    0,    0,   235,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   287, 0x1224, 100,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   288,     -1,  50,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 11: pl04_sp30 */
const Sint32 pl04_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   363,     -1,  19,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364, 0x3018, 104,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1022,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   367,     -1,  93,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,  93,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369, 0x1022,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370,     -1,  94,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,  94,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366, 0x1022,  94,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  94,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  94,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369, 0x1022,  94,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   370,     -1,  95,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1,  95,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   366, 0x1022,  95,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   367,     -1,  95,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   367,     -1,  95,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl04_sp40 */
const Sint32 pl04_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   363,     -1, 117,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364, 0x3019, 105,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  86,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1022,  87,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   367,     -1,  88,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,  88,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369, 0x1022,  88,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370,     -1,  89,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,  89,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366, 0x1022,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  90,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   367,     -1,  90,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   363,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364, 0x3019, 108,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1, 109,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1022, 109,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   367,     -1, 110,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1, 110,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369, 0x1022, 110,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1, 111,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1, 111,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1022, 111,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1, 112,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   367,     -1, 112,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 48: pl04_sp90 */
const Sint32 pl04_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   375, 0x301a,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    2,   376, 0x1050,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     8,          0,    1,    3,   377,     -1,  78,  116,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    4,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 8: pl04_sp20 (8 + atck_level) */
const Sint32 pl04_own_08[] = {
	CG_FRAME(     6,          0,    0,    0,   374,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   375, 0x301a,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   376, 0x1050,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     8,          0,    1,    3,   377,     -1,  78,   33,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    4,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_09[] = {
	CG_FRAME(     7,          0,    0,    0,   374,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   375, 0x301a,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   376, 0x1050,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    10,          0,    1,    3,   377,     -1,  78,   34,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    4,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_10[] = {
	CG_FRAME(     8,          0,    0,    0,   374,     -1,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   375, 0x301a,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   376, 0x1050,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    12,          0,    1,    3,   377,     -1,  78,   35,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    4,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_56[] = {
	CG_FRAME(     2,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   387,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    38,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   287,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   288,     -1,  49,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   288,     -1,  49,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    2,    0,   287,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 46: pl04_nage_int */
const Sint32 pl04_own_46[] = {
	CG_FRAME(     7,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl04_own_46_loop[] = {
	CG_FRAME(    10,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_NEXT( pl04_own_46_loop ),
};

/* own 47: nage_kami00 */
const Sint32 pl04_own_47[] = {
	CG_FRAME(     9,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_50[] = {
	CG_FRAME(    16,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
};

const Sint32 pl04_own_50_loop[] = {
	CG_FRAME(    12,          0,    0,    1,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_NEXT( pl04_own_50_loop ),
};

const Sint32 pl04_own_51[] = {
	CG_FRAME(     8,          0,    0,    1,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    48,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 45: pl04_nage_int */
const Sint32 pl04_own_45[] = {
	CG_FRAME(    16,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399, 0x301c,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    2,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    76,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    77,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    78,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl04_sp10 (2 + atck_level) */
const Sint32 pl04_own_02[] = {
	CG_FRAME(    10,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_03[] = {
	CG_FRAME(    10,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_04[] = {
	CG_FRAME(    10,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 5: pl04_sp10 */
const Sint32 pl04_own_05[] = {
	CG_FRAME(    20,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

const Sint32 pl04_own_05_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_NEXT( pl04_own_05_loop ),
};

/* own 6: pl04_sp13, nage_pdrive01 */
const Sint32 pl04_own_06[] = {
	CG_FRAME(     5,          0,    0,   15,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    70,     -1,   1,    0,   3,    19,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
};

/* own 7: pl04_sp15, nage_pdrive03 */
const Sint32 pl04_own_07[] = {
	CG_FRAME(     8,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   387,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   390,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   1,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_53[] = {
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 35: pl04_sp80 */
const Sint32 pl04_own_35[] = {
	CG_FRAME(     2,          0,    0,    0,    38,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   290,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   385,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_36[] = {
	CG_FRAME(    16,          0,    0,    0,   380,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   382,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    60,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   384,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    61,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,  18,    0,   2,     0,   0,     0,   0,        0,    61,      0,    0,     0 ),
};

/* own 37: pl04_sp82, pl04_sp86 */
const Sint32 pl04_own_37[] = {
	CG_FRAME(     7,          0,    0,    0,    70,     -1,  21,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_38[] = {
	CG_FRAME(     7,          0,    0,    0,    73,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_39[] = {
	CG_FRAME(    16,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   311,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

const Sint32 pl04_own_42[] = {
	CG_FRAME(    20,          0,    0,    1,   356,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    62,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   357,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   360,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
};

/* own 28: pl04_sp62 */
const Sint32 pl04_own_28[] = {
	CG_FRAME(    12,          0,    0,    0,   116,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   117,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   356,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   357,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   358,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   360,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
};

/* own 29: pl04_sp65; own 43: pl04_sp8d */
const Sint32 pl04_own_29[] = {
	CG_FRAME(    16,          0,    0,    0,   361,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   362,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    4,    70,     -1,  16,    0,   3,    19,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
};

/* own 30: pl04_sp67 */
const Sint32 pl04_own_30[] = {
	CG_FRAME(     8,          0,    0,    0,    73,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl04_sp71 */
const Sint32 pl04_own_31[] = {
	CG_FRAME(    16,          0,    0,    0,   116,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   398,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   402,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   397,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    3,   336,     -1,  16,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
};

/* own 32: pl04_sp74 */
const Sint32 pl04_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   339,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
};

/* own 33: pl04_sp75 */
const Sint32 pl04_own_33[] = {
	CG_FRAME(     8,          0,    0,    0,   340,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   341,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   342,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   345,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 34: pl04_sp77 */
const Sint32 pl04_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   344,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 13: pl04_sp50 */
const Sint32 pl04_own_13[] = {
	CG_FRAME(     3,          0,    0,    0,   114,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   114,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 14: pl04_sp52 */
const Sint32 pl04_own_14[] = {
	CG_FRAME(    16,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    2,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
};

const Sint32 pl04_own_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_NEXT( pl04_own_14_loop ),
};

/* own 15: pl04_sp53 */
const Sint32 pl04_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
};

const Sint32 pl04_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
	CG_NEXT( pl04_own_15_loop ),
};

/* own 16: pl04_sp53, pl04_sp54, pl04_sp56 */
const Sint32 pl04_own_16[] = {
	CG_FRAME(     3,          0,    0,    1,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_NEXT( pl04_own_16 ),
};

/* own 17: pl04_sp55 */
const Sint32 pl04_own_17[] = {
	CG_FRAME(     5,          0,    0,   15,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    52,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    53,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    54,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
};

const Sint32 pl04_own_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
	CG_NEXT( pl04_own_17_loop ),
};

/* own 18: pl04_sp55, pl04_sp57; own 40: pl04_sp88 */
const Sint32 pl04_own_18[] = {
	CG_FRAME(    12,          0,    0,   15,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   318,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
};

const Sint32 pl04_own_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_NEXT( pl04_own_18_loop ),
};

/* own 19: pl04_sp59; own 41: pl04_sp8a */
const Sint32 pl04_own_19[] = {
	CG_FRAME(     8,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_19_loop ),
};

/* own 22: pl04_sp60 (22 + atck_level), pl04_sp70 (22 + atck_level) */
const Sint32 pl04_own_22[] = {
	CG_FRAME(    12,          0,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_22_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   347,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_22_loop ),
};

/* own 20: pl04_sp57 */
const Sint32 pl04_own_20[] = {
	CG_FRAME(    12,          0,    0,   15,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   318,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
};

const Sint32 pl04_own_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_NEXT( pl04_own_20_loop ),
};

const Sint32 pl04_own_23[] = {
	CG_FRAME(    12,          0,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   347,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_23_loop ),
};

const Sint32 pl04_own_24[] = {
	CG_FRAME(    12,          0,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_24_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   347,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   346,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_24_loop ),
};

/* own 25: pl04_sp62 (25 + atck_level) */
const Sint32 pl04_own_25[] = {
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_26[] = {
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_27[] = {
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: pl04_sp52 */
const Sint32 pl04_own_21[] = {
	CG_FRAME(    10,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117, 0x300e,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 44: pl04_nage_int */
const Sint32 pl04_own_44[] = {
	CG_FRAME(    12,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

const Sint32 pl04_own_44_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_NEXT( pl04_own_44_loop ),
};

/* own 49: pl04_sp83 */
const Sint32 pl04_own_49[] = {
	CG_FRAME(     8,          0,    0,    0,    73,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    38,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl04_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl04_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl04_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl04_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,   124,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   127,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_60[] = {
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl04_shot_tbl[] = {
	pl04_shot_00, pl04_shot_01, pl04_shot_02, 0,
};

const Sint32 pl04_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_shot_01[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl04_shot_02[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl04_ef_tbl[] = {
	pl04_ef_00, pl04_ef_01, pl04_ef_02, pl04_ef_03, pl04_ef_04, pl04_ef_05,
	pl04_ef_06, pl04_ef_07, pl04_ef_08, 0,
};

const Sint32 pl04_ef_00[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl04_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    28,     -1 ),
};

const Sint32 pl04_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    29,     -1 ),
};

const Sint32 pl04_ef_03[] = {
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,    0,   0,     0,  31,     0,  -1,      255,     2,      0,    0,     0 ),
	CG_FRAME(    32,          0,   -1,   -1,     2, 0x0000,  33,    0, 255,    -1,   2,  -128,   0,        0,    34,      0,  255,   255 ),
	0x00005f50,
};

const Sint32 pl04_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    35,     -1 ),
};

const Sint32 pl04_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl04_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl04_ef_07[] = {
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
	CG_NEXT( pl04_ef_07 ),
};

const Sint32 pl04_ef_08[] = {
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
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

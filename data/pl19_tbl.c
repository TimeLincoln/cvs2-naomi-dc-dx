/* Rugal (fighter 25): the animations, PL19_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl19_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl19_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl19.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl19_GROUP_tbl     a group's animations
   pl19_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl19_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl19_shot_NN, pl19_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl19_unused_NN     frames that nothing reaches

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

extern const Sint32 pl19_nml_00[], pl19_nml_01[], pl19_nml_02[], pl19_nml_03[], pl19_nml_04[], pl19_nml_05[],
	pl19_nml_06[], pl19_nml_06_loop[], pl19_nml_07[], pl19_nml_08[], pl19_nml_09[], pl19_nml_09_loop[],
	pl19_nml_10[], pl19_nml_11[], pl19_nml_12[], pl19_nml_12_loop[], pl19_nml_13[], pl19_nml_14[],
	pl19_nml_15[], pl19_nml_15_loop[], pl19_nml_16[], pl19_nml_16_loop[], pl19_nml_17[], pl19_nml_17_loop[],
	pl19_own_33[], pl19_own_33_loop[], pl19_nml_18[], pl19_nml_51[], pl19_nml_19[], pl19_nml_19_loop[],
	pl19_nml_62[], pl19_nml_62_loop[], pl19_nml_32[], pl19_nml_34[], pl19_nml_37[], pl19_nml_38[],
	pl19_nml_33[], pl19_nml_35[], pl19_nml_21[], pl19_nml_22[], pl19_nml_23[], pl19_nml_23_loop[],
	pl19_nml_24[], pl19_nml_25[], pl19_nml_26[], pl19_nml_26_loop[], pl19_nml_27[], pl19_nml_28[],
	pl19_nml_29[], pl19_nml_29_loop[], pl19_nml_64[], pl19_nml_65[], pl19_nml_66[], pl19_nml_69[],
	pl19_nml_70[], pl19_nml_30[], pl19_nml_30_loop[], pl19_nml_31[], pl19_nml_31_loop[], pl19_nml_39[],
	pl19_nml_39_loop[], pl19_nml_40[], pl19_nml_36[], pl19_nml_81[], pl19_nml_83[], pl19_nml_80[],
	pl19_nml_82[], pl19_nml_44[], pl19_nml_45[], pl19_nml_42[], pl19_dm_00[], pl19_dm_01[], pl19_dm_01_loop[],
	pl19_dm_02[], pl19_dm_02_loop[], pl19_dm_03[], pl19_dm_03_loop[], pl19_dm_04[], pl19_dm_04_loop[],
	pl19_dm_05[], pl19_dm_05_loop[], pl19_dm_06[], pl19_dm_06_loop[], pl19_dm_07[], pl19_dm_07_loop[],
	pl19_dm_08[], pl19_dm_08_loop[], pl19_dm_09[], pl19_dm_09_loop[], pl19_dm_34[], pl19_dm_19[],
	pl19_dm_19_loop[], pl19_dm_20[], pl19_dm_21[], pl19_dm_22[], pl19_dm_27[], pl19_dm_32[], pl19_dm_32_loop[],
	pl19_dm_33[], pl19_dm_33_loop[], pl19_nml_67[], pl19_nml_68[], pl19_nml_61[], pl19_nml_52[], pl19_dm_44[],
	pl19_dm_35[], pl19_dm_45[], pl19_dm_23[], pl19_dm_23_loop[], pl19_dm_46[], pl19_dm_36[], pl19_dm_37[],
	pl19_dm_39[], pl19_dm_41[], pl19_dm_42[], pl19_dm_24[], pl19_dm_24_loop[], pl19_dm_26[], pl19_dm_25[],
	pl19_dm_25_loop[], pl19_dm_47[], pl19_dm_47_loop[], pl19_dm_48[], pl19_dm_48_loop[], pl19_atck_00[],
	pl19_atck_04[], pl19_atck_02[], pl19_atck_05[], pl19_atck_06[], pl19_atck_07[], pl19_atck_08[],
	pl19_atck_09[], pl19_atck_10[], pl19_atck_11[], pl19_atck_12[], pl19_atck_13[], pl19_atck_14[],
	pl19_atck_15[], pl19_atck_16[], pl19_atck_17[], pl19_atck_18[], pl19_atck_18_loop[], pl19_atck_24[],
	pl19_atck_19[], pl19_atck_20[], pl19_atck_26[], pl19_atck_21[], pl19_atck_27[], pl19_atck_22[],
	pl19_atck_28[], pl19_atck_23[], pl19_nml_50[], pl19_own_00[], pl19_own_00_loop[], pl19_own_14[],
	pl19_own_14_loop[], pl19_own_15[], pl19_own_15_loop[], pl19_own_16[], pl19_own_16_loop[], pl19_own_17[],
	pl19_own_17_loop[], pl19_own_20[], pl19_own_21[], pl19_own_22[], pl19_own_57[], pl19_own_57_loop[],
	pl19_own_08[], pl19_own_08_loop[], pl19_own_11[], pl19_own_03[], pl19_unused_00[], pl19_own_04[],
	pl19_own_04_loop[], pl19_own_05[], pl19_own_05_loop[], pl19_own_06[], pl19_own_06_loop[], pl19_own_07[],
	pl19_nml_54[], pl19_nml_55[], pl19_nml_56[], pl19_own_55[], pl19_own_55_loop[], pl19_own_56[],
	pl19_own_56_loop[], pl19_own_54[], pl19_own_23[], pl19_own_24[], pl19_own_26[], pl19_own_26_loop[],
	pl19_own_29[], pl19_own_29_loop[], pl19_own_28[], pl19_own_28_loop[], pl19_own_27[], pl19_own_27_loop[],
	pl19_own_25[], pl19_own_25_loop[], pl19_own_34[], pl19_own_41[], pl19_own_42[], pl19_own_35[],
	pl19_own_38[], pl19_own_38_loop[], pl19_own_37[], pl19_own_37_loop[], pl19_own_43[], pl19_own_43_loop[],
	pl19_own_40[], pl19_own_40_loop[], pl19_own_44[], pl19_own_44_loop[], pl19_own_39[], pl19_own_39_loop[],
	pl19_own_36[], pl19_own_36_loop[], pl19_own_45[], pl19_own_46[], pl19_own_47[], pl19_own_48[],
	pl19_own_48_loop[], pl19_own_49[], pl19_own_49_loop[], pl19_own_50[], pl19_own_50_loop[], pl19_own_51[],
	pl19_own_51_loop[], pl19_own_52[], pl19_own_53[], pl19_own_60[], pl19_own_60_loop[], pl19_own_61[],
	pl19_own_61_loop[], pl19_own_62[], pl19_own_62_loop[], pl19_own_70[], pl19_own_70_loop[], pl19_own_71[],
	pl19_own_71_loop[], pl19_own_72[], pl19_own_72_loop[], pl19_own_73[], pl19_own_73_loop[], pl19_own_74[],
	pl19_own_30[], pl19_own_31[], pl19_own_32[], pl19_own_64[], pl19_nml_71[], pl19_nml_72[], pl19_ef_00[],
	pl19_ef_02[], pl19_ef_03[], pl19_ef_04[], pl19_ef_05[], pl19_ef_06[], pl19_ef_07[], pl19_ef_09[],
	pl19_ef_10[], pl19_ef_08[], pl19_ef_11[], pl19_ef_12[], pl19_ef_12_loop[], pl19_ef_13[], pl19_ef_13_loop[],
	pl19_ef_14[], pl19_ef_15[], pl19_ef_16[], pl19_ef_17[], pl19_ef_18[], pl19_ef_19[], pl19_ef_20[],
	pl19_ef_21[], pl19_ef_22[], pl19_ef_23[], pl19_ef_24[], pl19_ef_25[], pl19_ef_26[], pl19_ef_27[],
	pl19_ef_28[], pl19_ef_29[], pl19_ef_30[], pl19_ef_31[], pl19_ef_32[], pl19_ef_33[], pl19_ef_34[],
	pl19_ef_35[], pl19_ef_36[], pl19_ef_37[], pl19_ef_38[], pl19_ef_39[], pl19_ef_40[], pl19_ef_41[],
	pl19_ef_48[], pl19_shot_00[], pl19_shot_00_loop[], pl19_shot_01[], pl19_shot_01_loop[], pl19_shot_02[],
	pl19_shot_02_loop[], pl19_shot_03[], pl19_shot_03_loop[], pl19_shot_06[], pl19_shot_06_loop[],
	pl19_shot_07[], pl19_shot_07_loop[], pl19_shot_08[], pl19_shot_08_loop[], pl19_shot_09[], pl19_shot_10[],
	pl19_shot_11[], pl19_shot_13[], pl19_shot_14[], pl19_shot_15[];
extern const Sint32 *const pl19_unk_04[], *const pl19_nml_tbl[], *const pl19_own_tbl[], *const pl19_atck_tbl[],
	*const pl19_dm_tbl[], *const pl19_ef_tbl[], *const pl19_shot_tbl[];
extern const Sint32 *const *const pl19_grp_tbl[];
extern const void *const pl19_char_head[];

const void *const pl19_char_head[] = {
	pl19_grp_tbl, pl19_unk_04, pl19_shot_tbl, pl19_ef_tbl,
};

const Sint32 *const pl19_unk_04[] = {
	pl19_nml_00, pl19_own_55, pl19_own_56, pl19_own_38, pl19_own_40, pl19_own_41,
	pl19_own_42, pl19_own_26, pl19_own_29, pl19_own_64, pl19_own_28, 0,
};

const Sint32 *const *const pl19_grp_tbl[] = {
	pl19_nml_tbl, pl19_dm_tbl, pl19_own_tbl, pl19_atck_tbl, pl19_nml_tbl, pl19_dm_tbl,
	pl19_own_tbl, pl19_atck_tbl, pl19_nml_tbl, pl19_dm_tbl, pl19_own_tbl, pl19_atck_tbl,
};

const Sint32 *const pl19_nml_tbl[] = {
	pl19_nml_00, pl19_nml_01, pl19_nml_02, pl19_nml_03, pl19_nml_04, pl19_nml_05,
	pl19_nml_06, pl19_nml_07, pl19_nml_08, pl19_nml_09, pl19_nml_10, pl19_nml_11,
	pl19_nml_12, pl19_nml_13, pl19_nml_14, pl19_nml_15, pl19_nml_16, pl19_nml_17,
	pl19_nml_18, pl19_nml_19, pl19_nml_18, pl19_nml_21, pl19_nml_22, pl19_nml_23,
	pl19_nml_24, pl19_nml_25, pl19_nml_26, pl19_nml_27, pl19_nml_28, pl19_nml_29,
	pl19_nml_30, pl19_nml_31, pl19_nml_32, pl19_nml_33, pl19_nml_34, pl19_nml_35,
	pl19_nml_36, pl19_nml_37, pl19_nml_38, pl19_nml_39, pl19_nml_40, pl19_nml_02,
	pl19_nml_42, pl19_nml_42, pl19_nml_44, pl19_nml_45, pl19_nml_44, pl19_nml_45,
	pl19_nml_44, pl19_nml_45, pl19_nml_50, pl19_nml_51, pl19_nml_52, pl19_nml_52,
	pl19_nml_54, pl19_nml_55, pl19_nml_56, pl19_nml_56, pl19_nml_50, pl19_nml_50,
	pl19_nml_00, pl19_nml_61, pl19_nml_62, pl19_nml_00, pl19_nml_64, pl19_nml_65,
	pl19_nml_66, pl19_nml_67, pl19_nml_68, pl19_nml_69, pl19_nml_70, pl19_nml_71,
	pl19_nml_72, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00,
	pl19_nml_00, pl19_nml_00, pl19_nml_80, pl19_nml_81, pl19_nml_82, pl19_nml_83,
	0,
};

const Sint32 *const pl19_own_tbl[] = {
	pl19_own_00, pl19_own_00, pl19_own_00, pl19_own_03, pl19_own_04, pl19_own_05,
	pl19_own_06, pl19_own_07, pl19_own_08, pl19_own_08, pl19_own_08, pl19_own_11,
	pl19_own_11, pl19_own_11, pl19_own_14, pl19_own_15, pl19_own_16, pl19_own_17,
	pl19_own_17, pl19_own_17, pl19_own_20, pl19_own_21, pl19_own_22, pl19_own_23,
	pl19_own_24, pl19_own_25, pl19_own_26, pl19_own_27, pl19_own_28, pl19_own_29,
	pl19_own_30, pl19_own_31, pl19_own_32, pl19_own_33, pl19_own_34, pl19_own_35,
	pl19_own_36, pl19_own_37, pl19_own_38, pl19_own_39, pl19_own_40, pl19_own_41,
	pl19_own_42, pl19_own_43, pl19_own_44, pl19_own_45, pl19_own_46, pl19_own_47,
	pl19_own_48, pl19_own_49, pl19_own_50, pl19_own_51, pl19_own_52, pl19_own_53,
	pl19_own_54, pl19_own_55, pl19_own_56, pl19_own_57, pl19_own_17, pl19_own_21,
	pl19_own_60, pl19_own_61, pl19_own_62, pl19_own_62, pl19_own_64, pl19_own_64,
	pl19_own_64, pl19_own_64, pl19_own_64, pl19_own_64, pl19_own_70, pl19_own_71,
	pl19_own_72, pl19_own_73, pl19_own_74, pl19_own_74, 0,
};

const Sint32 *const pl19_atck_tbl[] = {
	pl19_atck_00, pl19_atck_00, pl19_atck_02, pl19_atck_02, pl19_atck_04, pl19_atck_05,
	pl19_atck_06, pl19_atck_07, pl19_atck_08, pl19_atck_09, pl19_atck_10, pl19_atck_11,
	pl19_atck_12, pl19_atck_13, pl19_atck_14, pl19_atck_15, pl19_atck_16, pl19_atck_17,
	pl19_atck_18, pl19_atck_19, pl19_atck_20, pl19_atck_21, pl19_atck_22, pl19_atck_23,
	pl19_atck_24, pl19_atck_19, pl19_atck_26, pl19_atck_27, pl19_atck_28, pl19_atck_23,
	0,
};

const Sint32 *const pl19_dm_tbl[] = {
	pl19_dm_00, pl19_dm_01, pl19_dm_02, pl19_dm_03, pl19_dm_04, pl19_dm_05,
	pl19_dm_06, pl19_dm_07, pl19_dm_08, pl19_dm_09, pl19_nml_21, pl19_nml_22,
	pl19_nml_23, pl19_nml_24, pl19_nml_25, pl19_nml_26, pl19_nml_27, pl19_nml_28,
	pl19_nml_29, pl19_dm_19, pl19_dm_20, pl19_dm_21, pl19_dm_22, pl19_dm_23,
	pl19_dm_24, pl19_dm_25, pl19_dm_26, pl19_dm_27, pl19_dm_19, pl19_dm_21,
	pl19_nml_30, pl19_nml_31, pl19_dm_32, pl19_dm_33, pl19_dm_34, pl19_dm_35,
	pl19_dm_36, pl19_dm_37, pl19_dm_37, pl19_dm_39, pl19_dm_39, pl19_dm_41,
	pl19_dm_42, pl19_nml_52, pl19_dm_44, pl19_dm_45, pl19_dm_46, pl19_dm_47,
	pl19_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl19_win0, pl19_appear1, vs03_appear1, vs0a_appear1, vs1a_appear1, pl_init, pl_mv000,
   plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl19_nml_00[] = {
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl19_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl19_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl19_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl19_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl19_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   182,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl19_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl19_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   187,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   182,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl19_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl19_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_17_loop ),
};

/* own 33: pl19_sp62 */
const Sint32 pl19_own_33[] = {
	CG_FRAME(     5,          0,    0,    0,   180, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_33_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl19_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   171,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl19_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   178,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl19_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   177,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_19_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl19_nml_62[] = {
	CG_FRAME(     4,          0,    0,    1,   189,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   191,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   180,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl19_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl19_nml_34[] = {
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl19_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   212,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl19_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   185,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl19_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl19_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl19_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl19_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl19_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl19_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl19_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   198,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl19_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   198,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   197,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl19_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   313,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   314,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl19_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   314,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   313,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_29_loop ),
};

const Sint32 pl19_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   314,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   313,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl19_nml_69[] = {
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl19_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl19_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   228,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl19_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   199,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl19_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl19_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 36: pl19_appear0 */
const Sint32 pl19_nml_36[] = {
	CG_FRAME(    88,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: pl19_appear0 */
const Sint32 pl19_nml_81[] = {
	CG_FRAME(    88,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 83: vs0a_appear0 */
const Sint32 pl19_nml_83[] = {
	CG_FRAME(    88,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273, 0xf003,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    52,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: vs1a_appear0 */
const Sint32 pl19_nml_80[] = {
	CG_FRAME(  -124,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274, 0xf004,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    68,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 82: vs03_appear0 */
const Sint32 pl19_nml_82[] = {
	CG_FRAME(     1,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(   124,          0,    0,    0,   272, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   272, 0x1029,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   272, 0x1328,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   196,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272, 0x1430,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    21,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   272, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   504, 0x3028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   510, 0x1051,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   512,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    4,   272, 0x1051,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   287, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   293, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   295, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl19_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   772,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   773,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   774,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   803,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   806,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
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
	CG_FRAME(     8,          0,    0,   23,   793,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   781,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   782,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_00 ),
};

const Sint32 pl19_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   766,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   767,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   766,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_01_loop ),
};

const Sint32 pl19_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   767,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   767,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   766,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl19_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   768,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   769,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   768,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   767,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   766,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_03_loop ),
};

const Sint32 pl19_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   770,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   770,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_04_loop ),
};

const Sint32 pl19_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   771,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   772,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   770,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl19_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   772,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   773,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   771,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   770,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_06_loop ),
};

const Sint32 pl19_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   775,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   776,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   775,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_07_loop ),
};

const Sint32 pl19_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   776,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   777,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   776,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   775,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_08_loop ),
};

const Sint32 pl19_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   777,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   778,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   776,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   775,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_09_loop ),
};

const Sint32 pl19_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   772,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl19_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   784,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl19_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   785,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl19_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl19_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   788,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   789,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl19_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   790,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl19_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl19_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   791,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   792,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl19_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   793,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl19_dm_27 ),
};

const Sint32 pl19_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   774,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   774,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_32_loop ),
};

const Sint32 pl19_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   772,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   806,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   806,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   785,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl19_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   786,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl19_dm_33_loop ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl19_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   227,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   227,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   227,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl19_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   608,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   608,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   608,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl19_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   315,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   317,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl19_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   250,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl19_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   251,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   253,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   254,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl19_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   819,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   820,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   780,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   781,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   782,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_23_loop ),
};

const Sint32 pl19_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   779,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   791,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   792,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl19_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   783,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl19_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   784,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl19_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   785,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl19_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   786,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl19_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   787,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl19_dm_42 ),
};

const Sint32 pl19_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   784,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   785,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   786,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   794,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   795,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   796,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   797,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   178,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl19_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   798,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   799,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   800,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   801,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   802,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   801,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   800,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   799,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl19_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   199,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl19_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   807,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   808,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   809,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   810,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   811,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   812,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   813,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   814, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   815,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   816,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   817,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   818,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   791, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   790,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   792,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   793,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_47_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   199,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl19_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   807,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   808,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   809,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   810,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   811,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   812,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   813,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   814, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   815,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   816,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   817,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   818,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   791, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   790,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   792,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   793,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_48_loop ),
};

const Sint32 pl19_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   320,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1120,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  28,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  28,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  29,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   333,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   447, 0x1221,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  76,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   451,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   355,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   19,    0,   358,     -1,  30,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359,     -1,  30,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,   362,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  32,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,  33,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  33,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  32,   75,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   340,     -1,  32,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457, 0x1224,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  78,   44,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  78,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   463,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_10[] = {
	CG_FRAME(     1,          0,    0,    0,   344,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   345, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  34,   21,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,  34,   21,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   349,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_11[] = {
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   376, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  35,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   378,     -1,  36,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,  36,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   380,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  37,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  37,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   389,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   469,     -1,  38,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   470,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   473,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   474,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   475,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   391,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x1322,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,  80,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,  81,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  81,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   404,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   405, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   406,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   407,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   408,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   409,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   409,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_16[] = {
	CG_FRAME(     3,          4,    0,    0,   476,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  82,   45,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   479,     -1,  82,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   483,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_17[] = {
	CG_FRAME(     3,          1,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   416,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   417,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   418,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   421,     -1,   3,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1120,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  57,   13,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_18_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   3,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   178,     -1,   3,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   421,     -1,   3,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1120,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  57,   17,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   421,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   484,     -1,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485, 0x1221,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,  83,   77,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   487,     -1,  83,   77,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,  83,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   489,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1322,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  41,   15,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,  41,   15,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   431,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427, 0x1322,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  41,   19,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,  41,   19,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   431,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433, 0x1123,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  58,   14,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   496,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433, 0x1123,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  58,   18,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   496,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,  42,   16,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  42,   16,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  42,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   496,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_28[] = {
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,  42,   20,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  42,   20,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  42,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   496,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

const Sint32 pl19_atck_23[] = {
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   3,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   3,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   439, 0x1325,   3,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  84,   76,   4,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   441,     -1,  84,   76,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442,     -1,  84,   76,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   443,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   445,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_atck_18_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl19_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

const Sint32 pl19_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   497, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   500,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   501,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   504, 0x3028,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   513,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_00_loop ),
};

/* own 14: pl19_sp30 (14 + atck_level) */
const Sint32 pl19_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,   514, 0x301a,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515, 0x1025,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   516,     -1,  44,   59,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  55,   60,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  56,   61,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_14_loop ),
};

const Sint32 pl19_own_15[] = {
	CG_FRAME(     3,          0,    0,    1,   514, 0x301a,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515, 0x1025,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   28,    1,   516,     -1,  44,   71,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  55,   72,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  56,   73,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_15_loop ),
};

const Sint32 pl19_own_16[] = {
	CG_FRAME(     2,          0,    0,    1,   514, 0x301a,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515, 0x1025,  59,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   516,     -1,  45,   62,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  45,   63,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  56,   64,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_16_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_16_loop ),
};

/* own 17: pl19_sp31 (17 + atck_level); own 58: pl19_sp82, pl19_spb1 */
const Sint32 pl19_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_17_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   524,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_17_loop ),
};

/* own 20: pl19_sp32 (20 + atck_level) */
const Sint32 pl19_own_20[] = {
	CG_FRAME(     8,          0,    0,    0,   180, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl19_spb2 */
const Sint32 pl19_own_21[] = {
	CG_FRAME(     7,          0,    0,    0,   180, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_22[] = {
	CG_FRAME(     6,          0,    0,    0,   180, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 57: pl19_sp82, pl19_spb0 */
const Sint32 pl19_own_57[] = {
	CG_FRAME(     3,          0,    0,    1,   514, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   28,    1,   516,     -1,  44,   78,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  55,   79,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  56,   80,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_57_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_57_loop ),
};

/* own 8: pl19_sp20 (8 + atck_level) */
const Sint32 pl19_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   320, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   525, 0x302a,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   528,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_08_loop ),
};

/* own 11: pl19_sp22 (11 + atck_level) */
const Sint32 pl19_own_11[] = {
	CG_FRAME(    16,          0,    0,    0,   526,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl19_sp10 */
const Sint32 pl19_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   529, 0x301d,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   534,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   538,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_unused_00 ),
};

/* own 4: pl19_sp11, pl19_sp12 (4 + kaiser_level) */
const Sint32 pl19_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_04_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   538,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_04_loop ),
};

const Sint32 pl19_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   539, 0x300f,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_05_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   540,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_05_loop ),
};

const Sint32 pl19_own_06[] = {
	CG_FRAME(     1,          0,    0,    0,   544,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_06_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_06_loop ),
};

/* own 7: pl19_sp12 */
const Sint32 pl19_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   548, 0x301e,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   549, 0x302c,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   561,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl19_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl19_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl19_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 55: pl19_sp81 (55 + atck_level), pl19_nage0 */
const Sint32 pl19_own_55[] = {
	CG_FRAME(    15,          0,    0,    0,   671, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   674, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    39,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    45,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   679, 0x1002,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   679, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   681,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_55_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_55_loop ),
};

/* own 56: pl19_nage0 */
const Sint32 pl19_own_56[] = {
	CG_FRAME(    15,          0,    0,    0,   684, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    47,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   685, 0x3006,   1,    0,   3,     0,   0,     0,   0,        0,    48,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   687, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   688,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   689,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   690,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    3,    0,   691,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_56_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_56_loop ),
};

/* own 54: pl19_spa0 */
const Sint32 pl19_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 23: pl19_sp40 */
const Sint32 pl19_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   564, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
};

/* own 24: pl19_sp41 */
const Sint32 pl19_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   565,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567, 0x1436,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571, 0x1436,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   572,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_24 ),
};

/* own 26: pl19_sp42 */
const Sint32 pl19_own_26[] = {
	CG_FRAME(    10,          0,    0,    1,   568, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   569, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
};

const Sint32 pl19_own_26_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_NEXT( pl19_own_26_loop ),
};

/* own 29: pl19_sp45 */
const Sint32 pl19_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,   573, 0x1430,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   573, 0x3032,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
};

const Sint32 pl19_own_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   574,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_NEXT( pl19_own_29_loop ),
};

/* own 28: pl19_sp45 */
const Sint32 pl19_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   576, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x1051,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_28_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_28_loop ),
};

/* own 27: pl19_sp42 */
const Sint32 pl19_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_27_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_27_loop ),
};

/* own 25: pl19_sp42 */
const Sint32 pl19_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   575, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_25_loop ),
};

/* own 34: pl19_sp70 */
const Sint32 pl19_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   563, 0x301c,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   563,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x300d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl19_sp77 */
const Sint32 pl19_own_41[] = {
	CG_FRAME(     3,          0,    0,    0,   575,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   576, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x1051,   1,    0,   0,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

/* own 42: pl19_sp78 */
const Sint32 pl19_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   686, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

/* own 35: pl19_sp73 */
const Sint32 pl19_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   565,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567, 0x1436,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571, 0x1436,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   572,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_35 ),
};

/* own 38: pl19_sp74 */
const Sint32 pl19_own_38[] = {
	CG_FRAME(     6,          0,    0,    1,   568, 0x300f,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   569, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_38_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_38_loop ),
};

/* own 37: pl19_sp74 */
const Sint32 pl19_own_37[] = {
	CG_FRAME(     6,          0,    0,    1,   568,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   569, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   569, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_37_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_37_loop ),
};

/* own 43: pl19_sp79 */
const Sint32 pl19_own_43[] = {
	CG_FRAME(     6,          0,    0,    1,   568, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_43_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_43_loop ),
};

/* own 40: pl19_sp77, pl19_sp7a */
const Sint32 pl19_own_40[] = {
	CG_FRAME(     1,          0,    0,    0,   573, 0x3032,   1,    0,   0,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   573, 0x1430,   1,    0,   0,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
};

const Sint32 pl19_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   573,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   574,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   573,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   574,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   573,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   574,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   573,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   574,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_NEXT( pl19_own_40_loop ),
};

/* own 44: pl19_sp7a */
const Sint32 pl19_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   575, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_44_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_44_loop ),
};

/* own 39: pl19_sp74 */
const Sint32 pl19_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_39_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_39_loop ),
};

/* own 36: pl19_sp74 */
const Sint32 pl19_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   575, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_36_loop ),
};

/* own 45: pl19_sp50 (45 + atck_level), pl19_sp90 (45 + atck_level) */
const Sint32 pl19_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   650, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   651,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   652,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   653,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3020,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   18,    18 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3029,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   18,    18 ),
	CG_FRAME(     2,          0,    0,    0,   624, 0x1025,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   19,    19 ),
	CG_FRAME(     2,          0,    0,    0,   625,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   20,    20 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   21,    21 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   22,    22 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  35,    0,   4,     0,   0,     0,   0,        0,     0,      0,   23,    23 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   24,    24 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   25,    25 ),
	CG_FRAME(     2,          0,    0,    0,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,    26 ),
	CG_FRAME(     2,          0,    0,    0,   632,     -1,  51,   42,   4,     0,   0,     0,   0,        0,     0,      0,   27,    27 ),
	CG_FRAME(     2,          0,    0,    0,   633, 0x3029,  51,   42,   4,     0,   0,     0,   0,        0,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   633, 0x1025,  50,    0,   4,     0,   0,     0,   0,        0,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   634,     -1,  50,    0,   4,     0,   0,     0,   0,        0,     0,      0,   29,    29 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   30,    30 ),
	CG_FRAME(     1,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,    31 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   650, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   651,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   652,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   653,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3020,  36,   46,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x1025,  36,   46,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624, 0x3029,  36,   46,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   625,     -1,  35,   47,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   632,     -1,  51,   48,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  50,   49,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633, 0x1025,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634, 0x3029,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 47: pl19_sp51 (47 + atck_level) */
const Sint32 pl19_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   650, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   651,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   652,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   653,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3020,  36,   52,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x1025,  36,   52,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624, 0x3029,  36,   52,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   625,     -1,  35,   53,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   626,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   632,     -1,  51,   54,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  50,   55,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633, 0x1025,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634, 0x3029,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   384,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 48: pl19_sp93 (48 + atck_level) */
const Sint32 pl19_own_48[] = {
	CG_FRAME(     6,          0,    0,    1,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   516,     -1,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x143c,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_48_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_48_loop ),
};

/* own 49: pl19_sp52 (49 + atck_level) */
const Sint32 pl19_own_49[] = {
	CG_FRAME(     4,          0,    0,    1,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   516,     -1,  45,   50,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  45,   51,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  45,   51,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_49_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_49_loop ),
};

const Sint32 pl19_own_50[] = {
	CG_FRAME(     4,          0,    0,    1,   514,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   516,     -1,  45,   56,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517, 0x143c,  45,   57,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x143c,  45,   57,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3029,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_50_loop ),
};

/* own 51: pl19_sp94 */
const Sint32 pl19_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_51_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   524,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_51_loop ),
};

/* own 52: pl19_sp95 */
const Sint32 pl19_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   180, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl19_sp80 (53 + atck_level), pl19_sp94 */
const Sint32 pl19_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   521,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   585,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,    0,   586, 0x3029,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,    0,   586, 0x1025,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     3,          0,    0,    0,   592,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   593,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   594,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_60[] = {
	CG_FRAME(     2,          0,    0,    1,   514,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   515,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   516,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_60_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_60_loop ),
};

const Sint32 pl19_own_61[] = {
	CG_FRAME(     5,          0,    0,    0,   585,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   586,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   587,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_61_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   594,     -1,  45,    0,  48,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_61_loop ),
};

const Sint32 pl19_own_62[] = {
	CG_FRAME(     5,          0,    0,    0,   585,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   586,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   587,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_62_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   594,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_62_loop ),
};

const Sint32 pl19_own_70[] = {
	CG_FRAME(     4,          0,    0,    0,   529, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   531, 0x1052,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_70_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_70_loop ),
};

const Sint32 pl19_own_71[] = {
	CG_FRAME(     4,          0,    0,    0,   529, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   531, 0x1052,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_71_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_71_loop ),
};

const Sint32 pl19_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   603, 0x300a,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   603, 0x302c,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_72_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   604,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   605,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   606,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_72_loop ),
};

const Sint32 pl19_own_73[] = {
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   603, 0x300a,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   603, 0x302c,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_73_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   604,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   605,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   606,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_73_loop ),
};

const Sint32 pl19_own_74[] = {
	CG_FRAME(     1,          0,    0,    0,   558,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl19_sp60 (30 + atck_level) */
const Sint32 pl19_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   607, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   610, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     2,          0,    0,    2,   613, 0x302d,  52,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   613, 0x300a,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   613, 0x302c,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   614,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   615,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   615,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   607, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   610, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     2,          0,    0,    2,   613, 0x300a,  52,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   614, 0x302d,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   614, 0x302c,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   615,     -1,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   615,     -1,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   607, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    1,   610, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     2,          0,    0,    2,   613, 0x300a,  52,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   614, 0x302d,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   614, 0x302c,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   615,     -1,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   615,     -1,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl19_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  29,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   333,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl19_nml_72[] = {
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   376, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  35,   86,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   378,     -1,  36,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,  36,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   380,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   381,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl19_ef_tbl[] = {
	pl19_ef_00, pl19_ef_00, pl19_ef_02, pl19_ef_03, pl19_ef_04, pl19_ef_05,
	pl19_ef_06, pl19_ef_07, pl19_ef_08, pl19_ef_09, pl19_ef_10, pl19_ef_11,
	pl19_ef_12, pl19_ef_13, pl19_ef_14, pl19_ef_15, pl19_ef_16, pl19_ef_17,
	pl19_ef_18, pl19_ef_19, pl19_ef_20, pl19_ef_21, pl19_ef_22, pl19_ef_23,
	pl19_ef_24, pl19_ef_25, pl19_ef_26, pl19_ef_27, pl19_ef_28, pl19_ef_29,
	pl19_ef_30, pl19_ef_31, pl19_ef_32, pl19_ef_33, pl19_ef_34, pl19_ef_35,
	pl19_ef_36, pl19_ef_37, pl19_ef_38, pl19_ef_39, pl19_ef_40, pl19_ef_41,
	pl19_ef_41, pl19_ef_41, pl19_ef_41, pl19_ef_41, pl19_ef_41, pl19_ef_41,
	pl19_ef_48, 0,
};

const Sint32 pl19_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    68,     -1 ),
};

const Sint32 pl19_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl19_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl19_ef_04[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   635,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   636,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   637,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   638,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   639,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   640,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   641,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   642,     -1 ),
};

const Sint32 pl19_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   643,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   644,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   645,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   646,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   647,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   648,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   649,     -1 ),
};

const Sint32 pl19_ef_07[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   595,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   596,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   597,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   598,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   599,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   600,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   601,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   602,     -1 ),
};

const Sint32 pl19_ef_09[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_10[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_08[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    67,     -1 ),
};

const Sint32 pl19_ef_11[] = {
	CG_EF_FRAME(   -96,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   299,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   300,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   301,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   302,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   307,     -1 ),
	CG_EF_FRAME(    88,          0,    0,    0,   308,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_12[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_12_loop[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl19_ef_12_loop ),
};

const Sint32 pl19_ef_13[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   738,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   739,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   740,     -1 ),
};

const Sint32 pl19_ef_13_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   696,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   697,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   698,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   699,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   700,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   701,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   702,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   703,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   704,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   705,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   706,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   707,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   708,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   709,     -1 ),
	CG_NEXT( pl19_ef_13_loop ),
};

const Sint32 pl19_ef_14[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   718,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   719,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   720,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   721,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   721,     -1 ),
};

const Sint32 pl19_ef_15[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   722,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   723,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   724,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   725,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   726,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   727,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   728,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   729,     -1 ),
	CG_NEXT( pl19_ef_15 ),
};

const Sint32 pl19_ef_16[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   742,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   743,     -1 ),
	CG_EF_FRAME(  -128,          0,    0,    0,   744,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   745,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   746,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   747,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    2,   748,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   749,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   752,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   753,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   754,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   755,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   756,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   757,     -1 ),
};

const Sint32 pl19_ef_17[] = {
	CG_FRAME(     4,          0,    0,    0,   710,     -1,   4,    0,   0,     0, 199,     2,  -1,      255,     4,      0,    0,     0 ),
	CG_FRAME(   -56,          2,   -1,   -1,     4, 0x0000, 201,    2, 255,    -1,   4,     0,   0,        0,   202,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   715,     -1,   4,    0,   0,     0, 204,     2,  -1,      255,     4,      0,    0,     0 ),
	CG_FRAME(   -51,          2,   -1,   -1,     4, 0x0000, 204,    2, 255,    -1,   4,     0,   0,        0,   203,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   714,     -1,   4,    0,   0,     0, 201,     2,  -1,      255,     4,      0,    0,     0 ),
	CG_FRAME(   -56,          2,   -1,   -1,     4, 0x0000, 199,    2, 255,    -1,   4,  -128,   0,        0,   198,      2,  255,   255 ),
	0x0000744c,
};

const Sint32 pl19_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   635,     -1 ),
};

const Sint32 pl19_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   636,     -1 ),
};

const Sint32 pl19_ef_20[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   637,     -1 ),
};

const Sint32 pl19_ef_21[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   638,     -1 ),
};

const Sint32 pl19_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   639,     -1 ),
};

const Sint32 pl19_ef_23[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   640,     -1 ),
};

const Sint32 pl19_ef_24[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   641,     -1 ),
};

const Sint32 pl19_ef_25[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   642,     -1 ),
};

const Sint32 pl19_ef_26[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   643,     -1 ),
};

const Sint32 pl19_ef_27[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   644,     -1 ),
};

const Sint32 pl19_ef_28[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   645,     -1 ),
};

const Sint32 pl19_ef_29[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   646,     -1 ),
};

const Sint32 pl19_ef_30[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   647,     -1 ),
};

const Sint32 pl19_ef_31[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   648,     -1 ),
};

const Sint32 pl19_ef_32[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   649,     -1 ),
};

const Sint32 pl19_ef_33[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   595,     -1 ),
};

const Sint32 pl19_ef_34[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   596,     -1 ),
};

const Sint32 pl19_ef_35[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   597,     -1 ),
};

const Sint32 pl19_ef_36[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   598,     -1 ),
};

const Sint32 pl19_ef_37[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   599,     -1 ),
};

const Sint32 pl19_ef_38[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   600,     -1 ),
};

const Sint32 pl19_ef_39[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   601,     -1 ),
};

const Sint32 pl19_ef_40[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   602,     -1 ),
};

const Sint32 pl19_ef_41[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   742,     -1 ),
};

const Sint32 pl19_ef_48[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    63,     -1 ),
	CG_NEXT( pl19_ef_48 ),
};

const Sint32 *const pl19_shot_tbl[] = {
	pl19_shot_00, pl19_shot_01, pl19_shot_02, pl19_shot_03, pl19_shot_03, pl19_shot_03,
	pl19_shot_06, pl19_shot_07, pl19_shot_08, pl19_shot_09, pl19_shot_10, pl19_shot_11,
	pl19_shot_11, pl19_shot_13, pl19_shot_14, pl19_shot_15, 0,
};

const Sint32 pl19_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    33,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_00_loop ),
};

const Sint32 pl19_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    33,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_01_loop ),
};

const Sint32 pl19_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    33,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_02_loop ),
};

const Sint32 pl19_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     5,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_03_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,     5,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_03_loop ),
};

const Sint32 pl19_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_06_loop ),
};

const Sint32 pl19_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_07_loop ),
};

const Sint32 pl19_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_08_loop ),
};

const Sint32 pl19_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_09 ),
};

const Sint32 pl19_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_10 ),
};

const Sint32 pl19_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    99,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   100,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   101,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   102,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   103,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_13[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   106,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   107,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   108,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   110,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   111,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   113,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   114,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   125,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_14[] = {
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    51,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    52,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    53,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    54,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_15[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

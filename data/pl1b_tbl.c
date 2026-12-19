/* Benimaru (fighter 27): the animations, PL1B_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl1b_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl1b_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl1b.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl1b_GROUP_tbl     a group's animations
   pl1b_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl1b_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl1b_shot_NN, pl1b_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl1b_unused_NN     frames that nothing reaches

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

extern const Sint32 pl1b_nml_00[], pl1b_nml_01[], pl1b_nml_02[], pl1b_nml_03[], pl1b_nml_04[], pl1b_nml_05[],
	pl1b_nml_06[], pl1b_nml_06_loop[], pl1b_nml_07[], pl1b_nml_08[], pl1b_nml_09[], pl1b_nml_09_loop[],
	pl1b_nml_10[], pl1b_nml_11[], pl1b_nml_12[], pl1b_nml_12_loop[], pl1b_nml_13[], pl1b_nml_14[],
	pl1b_nml_15[], pl1b_nml_15_loop[], pl1b_nml_16[], pl1b_nml_16_loop[], pl1b_nml_17[], pl1b_nml_17_loop[],
	pl1b_nml_18[], pl1b_nml_51[], pl1b_nml_19[], pl1b_nml_19_loop[], pl1b_nml_32[], pl1b_nml_32_loop[],
	pl1b_nml_37[], pl1b_nml_34[], pl1b_nml_38[], pl1b_nml_33[], pl1b_nml_33_loop[], pl1b_nml_35[],
	pl1b_nml_21[], pl1b_nml_22[], pl1b_nml_23[], pl1b_nml_23_loop[], pl1b_nml_24[], pl1b_nml_25[],
	pl1b_nml_26[], pl1b_nml_26_loop[], pl1b_nml_27[], pl1b_nml_28[], pl1b_nml_29[], pl1b_nml_29_loop[],
	pl1b_nml_64[], pl1b_nml_65[], pl1b_nml_66[], pl1b_nml_62[], pl1b_nml_62_loop[], pl1b_nml_30[],
	pl1b_nml_30_loop[], pl1b_dm_31[], pl1b_dm_31_loop[], pl1b_nml_39[], pl1b_nml_39_loop[], pl1b_nml_40[],
	pl1b_nml_36[], pl1b_nml_80[], pl1b_nml_81[], pl1b_nml_44[], pl1b_nml_45[], pl1b_nml_45_loop[],
	pl1b_nml_46[], pl1b_nml_46_loop[], pl1b_nml_47[], pl1b_nml_42[], pl1b_nml_42_loop[], pl1b_dm_00[],
	pl1b_dm_01[], pl1b_dm_01_loop[], pl1b_dm_02[], pl1b_dm_02_loop[], pl1b_dm_03[], pl1b_dm_03_loop[],
	pl1b_dm_04[], pl1b_dm_04_loop[], pl1b_dm_05[], pl1b_dm_05_loop[], pl1b_dm_06[], pl1b_dm_06_loop[],
	pl1b_dm_07[], pl1b_dm_07_loop[], pl1b_dm_08[], pl1b_dm_08_loop[], pl1b_dm_09[], pl1b_dm_09_loop[],
	pl1b_dm_34[], pl1b_dm_19[], pl1b_dm_19_loop[], pl1b_dm_20[], pl1b_dm_21[], pl1b_dm_22[], pl1b_dm_27[],
	pl1b_dm_32[], pl1b_dm_32_loop[], pl1b_dm_33[], pl1b_dm_33_loop[], pl1b_nml_69[], pl1b_nml_70[],
	pl1b_nml_67[], pl1b_nml_68[], pl1b_nml_61[], pl1b_nml_52[], pl1b_dm_44[], pl1b_dm_35[], pl1b_dm_45[],
	pl1b_dm_23[], pl1b_dm_23_loop[], pl1b_dm_46[], pl1b_dm_36[], pl1b_dm_37[], pl1b_dm_39[], pl1b_dm_41[],
	pl1b_dm_42[], pl1b_dm_24[], pl1b_dm_24_loop[], pl1b_dm_26[], pl1b_dm_25[], pl1b_dm_25_loop[], pl1b_dm_47[],
	pl1b_dm_47_loop[], pl1b_dm_48[], pl1b_dm_48_loop[], pl1b_atck_00[], pl1b_atck_01[], pl1b_atck_06[],
	pl1b_atck_09[], pl1b_atck_02[], pl1b_atck_03[], pl1b_atck_04[], pl1b_atck_08[], pl1b_atck_10[],
	pl1b_atck_12[], pl1b_atck_13[], pl1b_atck_14[], pl1b_atck_15[], pl1b_atck_16[], pl1b_atck_17[],
	pl1b_atck_18[], pl1b_atck_19[], pl1b_atck_20[], pl1b_atck_21[], pl1b_atck_21_loop[], pl1b_atck_22[],
	pl1b_atck_23[], pl1b_atck_23_loop[], pl1b_atck_30[], pl1b_atck_30_loop[], pl1b_atck_31[],
	pl1b_atck_31_loop[], pl1b_atck_32[], pl1b_own_00[], pl1b_own_66[], pl1b_own_01[], pl1b_own_67[],
	pl1b_own_02[], pl1b_own_68[], pl1b_own_83[], pl1b_own_03[], pl1b_own_04[], pl1b_own_05[], pl1b_own_69[],
	pl1b_own_06[], pl1b_own_70[], pl1b_own_07[], pl1b_own_71[], pl1b_own_08[], pl1b_own_08_loop[],
	pl1b_own_09[], pl1b_own_10[], pl1b_own_60[], pl1b_own_63[], pl1b_own_64[], pl1b_own_65[], pl1b_own_75[],
	pl1b_own_11[], pl1b_own_11_loop[], pl1b_own_14[], pl1b_own_15[], pl1b_own_15_loop[], pl1b_own_18[],
	pl1b_own_21[], pl1b_own_21_loop[], pl1b_own_22[], pl1b_own_22_loop[], pl1b_own_23[], pl1b_own_23_loop[],
	pl1b_own_24[], pl1b_own_25[], pl1b_own_26[], pl1b_own_79[], pl1b_own_79_loop[], pl1b_own_80[],
	pl1b_own_80_loop[], pl1b_own_81[], pl1b_own_81_loop[], pl1b_own_82[], pl1b_own_82_loop[], pl1b_own_54[],
	pl1b_own_54_loop[], pl1b_own_55[], pl1b_own_55_loop[], pl1b_nml_58[], pl1b_own_57[], pl1b_own_58[],
	pl1b_own_58_loop[], pl1b_nml_54[], pl1b_nml_55[], pl1b_nml_56[], pl1b_nml_57[], pl1b_own_19[],
	pl1b_own_20[], pl1b_own_27[], pl1b_own_27_loop[], pl1b_own_28[], pl1b_own_29[], pl1b_own_29_loop[],
	pl1b_own_30[], pl1b_own_30_loop[], pl1b_own_31[], pl1b_own_31_loop[], pl1b_own_32[], pl1b_own_32_loop[],
	pl1b_own_33[], pl1b_own_34[], pl1b_own_35[], pl1b_own_72[], pl1b_own_59[], pl1b_own_78[], pl1b_own_36[],
	pl1b_own_36_loop[], pl1b_own_39[], pl1b_own_39_loop[], pl1b_own_42[], pl1b_own_45[], pl1b_own_47[],
	pl1b_own_47_loop[], pl1b_own_47_loop_loop[], pl1b_own_48[], pl1b_own_48_loop[], pl1b_own_51[],
	pl1b_own_51_loop[], pl1b_nml_31[], pl1b_shot_00[], pl1b_shot_00_loop[], pl1b_unused_00[], pl1b_unused_01[],
	pl1b_shot_06[], pl1b_shot_06_loop[], pl1b_shot_07[], pl1b_shot_07_loop[], pl1b_shot_08[],
	pl1b_shot_08_loop[], pl1b_shot_03[], pl1b_shot_03_loop[], pl1b_shot_09[], pl1b_shot_10[], pl1b_nml_71[],
	pl1b_nml_72[], pl1b_ef_54[], pl1b_ef_55[], pl1b_ef_00[], pl1b_ef_02[], pl1b_ef_03[], pl1b_ef_04[],
	pl1b_ef_05[], pl1b_ef_06[], pl1b_ef_07[], pl1b_ef_08[], pl1b_ef_09[], pl1b_ef_10[], pl1b_ef_11[],
	pl1b_ef_12[], pl1b_ef_13[], pl1b_ef_14[], pl1b_ef_15[], pl1b_ef_16[], pl1b_ef_17[], pl1b_ef_18[],
	pl1b_ef_19[], pl1b_ef_20[], pl1b_ef_21[], pl1b_ef_22[], pl1b_ef_23[], pl1b_ef_24[], pl1b_ef_25[],
	pl1b_ef_26[], pl1b_ef_27[], pl1b_ef_28[], pl1b_ef_29[], pl1b_ef_30[], pl1b_ef_31[], pl1b_ef_32[],
	pl1b_ef_33[], pl1b_ef_34[], pl1b_ef_35[], pl1b_ef_36[], pl1b_ef_37[], pl1b_ef_38[], pl1b_ef_39[],
	pl1b_ef_40[], pl1b_ef_41[], pl1b_ef_42[], pl1b_ef_43[], pl1b_ef_44[], pl1b_ef_45[], pl1b_ef_46[],
	pl1b_ef_47[], pl1b_ef_48[], pl1b_ef_49[], pl1b_ef_50[], pl1b_ef_51[], pl1b_ef_52[], pl1b_ef_53[],
	pl1b_ef_56[];
extern const Sint32 *const pl1b_unk_04[], *const pl1b_nml_tbl[], *const pl1b_own_tbl[], *const pl1b_atck_tbl[],
	*const pl1b_dm_tbl[], *const pl1b_shot_tbl[], *const pl1b_ef_tbl[];
extern const Sint32 *const *const pl1b_grp_tbl[];
extern const void *const pl1b_char_head[];

const void *const pl1b_char_head[] = {
	pl1b_grp_tbl, pl1b_unk_04, pl1b_shot_tbl, pl1b_ef_tbl,
};

const Sint32 *const pl1b_unk_04[] = {
	pl1b_nml_00, pl1b_own_54, pl1b_own_55, pl1b_nml_58, pl1b_own_57, pl1b_own_36,
	pl1b_own_45, pl1b_own_48, pl1b_own_27, 0,
};

const Sint32 *const *const pl1b_grp_tbl[] = {
	pl1b_nml_tbl, pl1b_dm_tbl, pl1b_own_tbl, pl1b_atck_tbl, pl1b_nml_tbl, pl1b_dm_tbl,
	pl1b_own_tbl, pl1b_atck_tbl, pl1b_nml_tbl, pl1b_dm_tbl, pl1b_own_tbl, pl1b_atck_tbl,
};

const Sint32 *const pl1b_nml_tbl[] = {
	pl1b_nml_00, pl1b_nml_01, pl1b_nml_02, pl1b_nml_03, pl1b_nml_04, pl1b_nml_05,
	pl1b_nml_06, pl1b_nml_07, pl1b_nml_08, pl1b_nml_09, pl1b_nml_10, pl1b_nml_11,
	pl1b_nml_12, pl1b_nml_13, pl1b_nml_14, pl1b_nml_15, pl1b_nml_16, pl1b_nml_17,
	pl1b_nml_18, pl1b_nml_19, pl1b_nml_18, pl1b_nml_21, pl1b_nml_22, pl1b_nml_23,
	pl1b_nml_24, pl1b_nml_25, pl1b_nml_26, pl1b_nml_27, pl1b_nml_28, pl1b_nml_29,
	pl1b_nml_30, pl1b_nml_31, pl1b_nml_32, pl1b_nml_33, pl1b_nml_34, pl1b_nml_35,
	pl1b_nml_36, pl1b_nml_37, pl1b_nml_38, pl1b_nml_39, pl1b_nml_40, pl1b_nml_02,
	pl1b_nml_42, pl1b_nml_42, pl1b_nml_44, pl1b_nml_45, pl1b_nml_46, pl1b_nml_47,
	pl1b_nml_45, pl1b_nml_46, pl1b_nml_31, pl1b_nml_51, pl1b_nml_52, pl1b_nml_52,
	pl1b_nml_54, pl1b_nml_55, pl1b_nml_56, pl1b_nml_57, pl1b_nml_58, pl1b_nml_58,
	pl1b_nml_00, pl1b_nml_61, pl1b_nml_62, pl1b_nml_00, pl1b_nml_64, pl1b_nml_65,
	pl1b_nml_66, pl1b_nml_67, pl1b_nml_68, pl1b_nml_69, pl1b_nml_70, pl1b_nml_71,
	pl1b_nml_72, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00,
	pl1b_nml_00, pl1b_nml_00, pl1b_nml_80, pl1b_nml_81, 0,
};

const Sint32 *const pl1b_own_tbl[] = {
	pl1b_own_00, pl1b_own_01, pl1b_own_02, pl1b_own_03, pl1b_own_04, pl1b_own_05,
	pl1b_own_06, pl1b_own_07, pl1b_own_08, pl1b_own_09, pl1b_own_10, pl1b_own_11,
	pl1b_own_11, pl1b_own_11, pl1b_own_14, pl1b_own_15, pl1b_own_15, pl1b_own_15,
	pl1b_own_18, pl1b_own_19, pl1b_own_20, pl1b_own_21, pl1b_own_22, pl1b_own_23,
	pl1b_own_24, pl1b_own_25, pl1b_own_26, pl1b_own_27, pl1b_own_28, pl1b_own_29,
	pl1b_own_30, pl1b_own_31, pl1b_own_32, pl1b_own_33, pl1b_own_34, pl1b_own_35,
	pl1b_own_36, pl1b_own_36, pl1b_own_36, pl1b_own_39, pl1b_own_39, pl1b_own_39,
	pl1b_own_42, pl1b_own_42, pl1b_own_42, pl1b_own_45, pl1b_own_45, pl1b_own_47,
	pl1b_own_48, pl1b_own_48, pl1b_own_48, pl1b_own_51, pl1b_own_51, pl1b_own_51,
	pl1b_own_54, pl1b_own_55, pl1b_nml_58, pl1b_own_57, pl1b_own_58, pl1b_own_59,
	pl1b_own_60, pl1b_own_60, pl1b_own_60, pl1b_own_63, pl1b_own_64, pl1b_own_65,
	pl1b_own_66, pl1b_own_67, pl1b_own_68, pl1b_own_69, pl1b_own_70, pl1b_own_71,
	pl1b_own_72, pl1b_own_72, pl1b_own_72, pl1b_own_75, pl1b_own_75, pl1b_own_75,
	pl1b_own_78, pl1b_own_79, pl1b_own_80, pl1b_own_81, pl1b_own_82, pl1b_own_83,
	0,
};

const Sint32 *const pl1b_atck_tbl[] = {
	pl1b_atck_00, pl1b_atck_01, pl1b_atck_02, pl1b_atck_03, pl1b_atck_04, pl1b_atck_04,
	pl1b_atck_06, pl1b_atck_06, pl1b_atck_08, pl1b_atck_09, pl1b_atck_10, pl1b_atck_10,
	pl1b_atck_12, pl1b_atck_13, pl1b_atck_14, pl1b_atck_15, pl1b_atck_16, pl1b_atck_17,
	pl1b_atck_18, pl1b_atck_19, pl1b_atck_20, pl1b_atck_21, pl1b_atck_22, pl1b_atck_23,
	pl1b_atck_18, pl1b_atck_19, pl1b_atck_20, pl1b_atck_21, pl1b_atck_22, pl1b_atck_23,
	pl1b_atck_30, pl1b_atck_31, pl1b_atck_32, 0,
};

const Sint32 *const pl1b_dm_tbl[] = {
	pl1b_dm_00, pl1b_dm_01, pl1b_dm_02, pl1b_dm_03, pl1b_dm_04, pl1b_dm_05,
	pl1b_dm_06, pl1b_dm_07, pl1b_dm_08, pl1b_dm_09, pl1b_nml_21, pl1b_nml_22,
	pl1b_nml_23, pl1b_nml_24, pl1b_nml_25, pl1b_nml_26, pl1b_nml_27, pl1b_nml_28,
	pl1b_nml_29, pl1b_dm_19, pl1b_dm_20, pl1b_dm_21, pl1b_dm_22, pl1b_dm_23,
	pl1b_dm_24, pl1b_dm_25, pl1b_dm_26, pl1b_dm_27, pl1b_dm_19, pl1b_dm_21,
	pl1b_nml_30, pl1b_dm_31, pl1b_dm_32, pl1b_dm_33, pl1b_dm_34, pl1b_dm_35,
	pl1b_dm_36, pl1b_dm_37, pl1b_dm_37, pl1b_dm_39, pl1b_dm_39, pl1b_dm_41,
	pl1b_dm_42, pl1b_nml_52, pl1b_dm_44, pl1b_dm_45, pl1b_dm_46, pl1b_dm_47,
	pl1b_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl1b_win0, pl1b_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl1b_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1b_nml_01[] = {
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1b_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl1b_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1b_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1b_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1b_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1b_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   181,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   182,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   140,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1b_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl1b_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1b_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   160,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1b_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   161,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1b_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   170,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_19_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1b_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_32_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_32_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl1b_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   204,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   207,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   209,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_37 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl1b_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 38: rate_run1 */
const Sint32 pl1b_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1b_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_33_loop ),
};

/* nml 35: rate_dash2 */
const Sint32 pl1b_nml_35[] = {
	CG_FRAME(     1,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1b_nml_21[] = {
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1b_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1b_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1b_nml_24[] = {
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1b_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   197,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1b_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   195,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl1b_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   374,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   375,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1b_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   375,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   374,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   374,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_29_loop ),
};

const Sint32 pl1b_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   371,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   370,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   373,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   372,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl1b_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   972,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   244,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   245,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_62_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_62_loop ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl1b_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   235,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   229,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   231,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   232,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   233,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl1b_dm_31[] = {
	CG_FRAME(     4,          0,    0,    1,   237,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   238,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   239,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   240,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   241,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   242,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   243,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   244,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   245,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   175,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1b_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1b_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 36: pl1b_appear0 */
const Sint32 pl1b_nml_36[] = {
	CG_FRAME(     2,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    0,   271, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl1b_appear0 */
const Sint32 pl1b_nml_80[] = {
	CG_FRAME(    40,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 81: pl1b_appear0 */
const Sint32 pl1b_nml_81[] = {
	CG_FRAME(    40,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

const Sint32 pl1b_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   282, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287, 0x302a,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(    28,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     9,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     9,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     9,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

const Sint32 pl1b_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_45_loop[] = {
	CG_FRAME(    18,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_45_loop ),
};

const Sint32 pl1b_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   355, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_46_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_46_loop ),
};

const Sint32 pl1b_nml_47[] = {
	CG_FRAME(     6,          0,    0,    0,   335, 0xf007,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1b_nml_42[] = {
	CG_FRAME(     7,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_42_loop ),
};

const Sint32 pl1b_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   943,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   944,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   945,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   946,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   947,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   948,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   949,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   950,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   951,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   981,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   980,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   979,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   978,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   961,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   962,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   963,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   964,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   965,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   966,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   967,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   968,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   969,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   970,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   971,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   958,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   959,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   960,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   956,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   957,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   957,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_00 ),
};

const Sint32 pl1b_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   943,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   944,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   943,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_01_loop ),
};

const Sint32 pl1b_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   944,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   945,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   944,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   943,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl1b_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   945,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   946,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   945,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   944,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   943,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_03_loop ),
};

const Sint32 pl1b_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   947,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   948,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   947,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_04_loop ),
};

const Sint32 pl1b_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   948,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   949,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   948,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   947,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1b_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   949,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   950,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   949,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   948,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   947,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_06_loop ),
};

const Sint32 pl1b_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   952,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   953,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   952,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_07_loop ),
};

const Sint32 pl1b_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   953,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   954,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   953,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   952,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_08_loop ),
};

const Sint32 pl1b_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   955,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   954,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   953,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   952,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_09_loop ),
};

const Sint32 pl1b_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   949,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl1b_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   962,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl1b_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl1b_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1b_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   966,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1b_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   967,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   968,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1b_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   969,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   970,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1b_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   971,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1b_dm_27 ),
};

const Sint32 pl1b_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   951,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   951,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_32_loop ),
};

const Sint32 pl1b_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   949,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   981,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   980,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   979,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   978,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   981,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   980,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   979,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   978,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl1b_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   964,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl1b_dm_33_loop ),
};

/* nml 69: max_start_set */
const Sint32 pl1b_nml_69[] = {
	CG_FRAME(     2,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl1b_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl1b_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   222,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   223,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   224,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   225,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   226,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    1,   227,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   227,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl1b_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   464,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   464,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl1b_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   376,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   377,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   378,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl1b_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   194,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   251,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl1b_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   253,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   254,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   255,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl1b_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   375,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   986,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   987,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   958,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   959,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   960,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_23_loop ),
};

const Sint32 pl1b_dm_46[] = {
	CG_FRAME(     5,          0,    0,    0,   956,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   957,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   969,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   970,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   971,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl1b_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   961,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl1b_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   962,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl1b_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl1b_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   964,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl1b_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   965,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl1b_dm_42 ),
};

const Sint32 pl1b_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   962,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   963,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   964,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   965,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   972,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   973,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   158,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   161,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1b_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   974,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   975,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   976,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   977,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   976,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   975,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1b_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   175,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1b_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   943,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   982,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   983,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   977,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   976,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   975,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   974,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   984,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   985,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   966, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   967,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   968,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   970,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   175,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1b_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   943,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   982,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   983,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   977,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   976,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   975,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   974,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   984,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   985,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   966, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   967,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   968,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   970,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_48_loop ),
};

const Sint32 pl1b_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   382, 0x1120,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   383,     -1,  30,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   384,     -1,  30,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   385,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   385,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   406, 0x1120,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   407,     -1,  30,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   408,     -1,  30,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   409,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   409,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_06[] = {
	CG_FRAME(     4,          0,    0,    0,   395, 0x1123,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,  67,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   399,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   505,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506, 0x1224,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507,     -1,  33,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,  33,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   509,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   510,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   511,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   485,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x1221,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  31,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   490,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   498,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   499, 0x1221,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  31,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,  31,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   502,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   503,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   504,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_04[] = {
	CG_FRAME(     2,          0,    4,    0,   411,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   412,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   413, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  31,   88,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   415,     -1,  31,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    8,    0,   416,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   417,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   419,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   420,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493, 0x1224,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,  30,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  30,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   492,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_10[] = {
	CG_FRAME(     3,          0,    0,    1,   428,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430, 0x1325,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  35,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   433,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   434, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    1,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   437, 0x1120,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   438,     -1,  36,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   439,     -1,  36,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   440,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   140,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   512,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   514,     -1,  72,   87,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  72,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   516,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   517,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   441,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x1322,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  38,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  38,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   447,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   448,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   449, 0x1123,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   450,     -1,  39,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   451,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   452,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   453,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_16[] = {
	CG_FRAME(     1,       0x0a,    0,    0,   518,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520, 0x1224,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521,     -1,  41,   86,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,  41,   86,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   526,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_17[] = {
	CG_FRAME(     3,          3,    0,    0,   454,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456, 0x1325,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  41,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   462,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   463,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   464, 0x1120,  71,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  71,   13,   4,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   466,     -1,  71,   13,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1,  71,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_19[] = {
	CG_FRAME(     5,          0,    0,    0,   464, 0x1221,  71,    0,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   465,     -1,  71,   89,   4,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   466,     -1,  71,   89,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1,  71,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   474, 0x1322,   3,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   475,     -1,  42,   15,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  42,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   478,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   479,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   161,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_21[] = {
	CG_FRAME(     3,          0,    0,    0,   469, 0x1123,  43,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  43,   14,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   471,     -1,  43,   14,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   473,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_21_loop ),
};

const Sint32 pl1b_atck_22[] = {
	CG_FRAME(     6,          0,    0,    0,   527, 0x1224,  44,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  73,   85,   4,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   529,     -1,  73,   85,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   530,     -1,  44,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   531,     -1,  44,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_51 ),
};

const Sint32 pl1b_atck_23[] = {
	CG_FRAME(     7,          0,    0,    0,   480, 0x1325,  44,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,  45,   16,   4,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   482,     -1,  45,   16,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,  44,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   484,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_23_loop ),
};

const Sint32 pl1b_atck_30[] = {
	CG_FRAME(     5,          0,    0,    1,   685, 0x300a,  46,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   686, 0x1025,  46,    0,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_30_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   687,     -1,  47,   37,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,  47,   37,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,  47,   96,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   690,     -1,  47,   96,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_30_loop ),
};

/* atck 31: pl1b_jatck01 */
const Sint32 pl1b_atck_31[] = {
	CG_FRAME(     4,          0,    0,    0,   691, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   692,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   693,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_31_loop ),
};

const Sint32 pl1b_atck_32[] = {
	CG_FRAME(     2,          0,    4,    0,   694,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   695, 0x1436,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    1,   696,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    1,   697,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   698, 0x1437,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   698, 0x1024,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   699, 0x300a,  49,   51,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   700,     -1,  50,   38,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   701,     -1,  50,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   702,     -1,  50,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   703,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   704,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_00[] = {
	CG_FRAME(     2,          0,    0,   -1,   532,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   533, 0x3018,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   534, 0x3028,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   535,     -1,  53,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,   -1,   536,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   537,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 66: pl1b_sp02 (66 + atck_level) */
const Sint32 pl1b_own_66[] = {
	CG_FRAME(    10,          0,    0,    0,   537,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   538,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   539,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_01[] = {
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   533, 0x3018,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   534, 0x3028,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   535,     -1,  53,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,   -1,   536,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   537,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_67[] = {
	CG_FRAME(    10,          0,    0,    0,   537,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   538,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   539,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_02[] = {
	CG_FRAME(     4,          0,    0,   -1,   532,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,   -1,   533, 0x3018,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   534, 0x3028,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   535,     -1,  53,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,   -1,   536,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   537,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_68[] = {
	CG_FRAME(    10,          0,    0,    0,   537,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   538,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   539,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_83[] = {
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_03[] = {
	CG_FRAME(    10,          0,    0,    1,   533, 0x302a,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   533,     -1,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_03 ),
};

const Sint32 pl1b_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   534, 0x3018,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535, 0x3028,  53,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   536,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   537,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   538,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   539,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   541,     -1,  53,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 5: pl1b_sp10 */
const Sint32 pl1b_own_05[] = {
	CG_FRAME(     1,          0,    0,   -1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   554, 0x3018,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   555, 0x3028,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   556,     -1,  56,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,   -1,   557,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   558,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 69: pl1b_sp12 (69 + atck_level) */
const Sint32 pl1b_own_69[] = {
	CG_FRAME(    10,          0,    0,    0,   558,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   559,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   560,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,  58,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_06[] = {
	CG_FRAME(     2,          0,    0,   -1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   554, 0x3018,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   555, 0x3028,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   556,     -1,  56,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,   -1,   557,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   558,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_70[] = {
	CG_FRAME(    10,          0,    0,    0,   558,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   559,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   560,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   561,     -1,  58,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_07[] = {
	CG_FRAME(     3,          0,    0,   -1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   554, 0x3018,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   555, 0x3028,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   556,     -1,  56,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,   -1,   557,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,   -1,   558,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_71[] = {
	CG_FRAME(    10,          0,    0,    0,   558,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   559,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   560,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   561,     -1,  58,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   562,     -1,   1,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 8: pl1b_sp20 (8 + atck_level) */
const Sint32 pl1b_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545, 0x3029,  59,   25,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  59,    0,   5,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   549,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   550,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   551,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x00004004,
};

const Sint32 pl1b_own_08_loop[] = {
	0xffff0228,
	0x00030001,
	0x00000000,
	0x00000000,
};

const Sint32 pl1b_own_09[] = {
	CG_FRAME(     3,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545, 0x3029,  59,   90,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  59,    0,   5,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     7,          0,    0,    0,   549,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   550,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545, 0x3029,  59,   26,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  59,    0,   5,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  60,    0,   5,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     6,          0,    0,    0,   549,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   551,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 60: pl1b_sp21 (60 + atck_level) */
const Sint32 pl1b_own_60[] = {
	CG_FRAME(     3,          0,    0,    1,   428, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430, 0x1025,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  35,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   433,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   434, 0x1440,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   435,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   436,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   436,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 63: pl1b_sp22 (63 + atck_level) */
const Sint32 pl1b_own_63[] = {
	CG_FRAME(     2,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   577, 0x143d,   1,  108,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   578,     -1,   1,   99,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_64[] = {
	CG_FRAME(     2,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   577, 0x143d,   1,  109,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   1,  101,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_65[] = {
	CG_FRAME(     2,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   577, 0x143d,   1,  110,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   1,  103,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 75: pl1b_sp24 (75 + atck_level) */
const Sint32 pl1b_own_75[] = {
	CG_FRAME(     4,          0,    0,    0,   583, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 11: pl1b_sp30 (11 + atck_level) */
const Sint32 pl1b_own_11[] = {
	CG_FRAME(     2,          0,    0,   -1,   532, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,   9,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,   -1,   602,     -1,   9,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   534, 0x301e,  52,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   535,     -1,  53,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,   -1,   536,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   537, 0x302b,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_11_loop[] = {
	CG_FRAME(     4,          0,    0,   -1,   603,     -1,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,   -1,   537, 0x302b,  54,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_11_loop ),
};

/* own 14: pl1b_sp34 */
const Sint32 pl1b_own_14[] = {
	CG_FRAME(    15,          0,    0,   -1,   537,     -1,  54,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   538,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   539,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   540,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   541,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,   -1,   541,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl1b_sp40 (15 + atck_level) */
const Sint32 pl1b_own_15[] = {
	CG_FRAME(     2,          0,    0,   -1,   553, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   554,     -1,   9,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,   -1,   604,     -1,   9,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   555, 0x301e,  55,    0,   0,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   556,     -1,  56,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,   -1,   557,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   558, 0x302b,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_15_loop[] = {
	CG_FRAME(     4,          0,    0,   -1,   605,     -1,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,   -1,   558, 0x302b,  57,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_15_loop ),
};

/* own 18: pl1b_sp44 */
const Sint32 pl1b_own_18[] = {
	CG_FRAME(    15,          0,    0,    0,   558,     -1,  57,    0,   0,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: pl1b_sp60 (21 + atck_level) */
const Sint32 pl1b_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   565, 0x1436,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_21_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_21_loop ),
};

const Sint32 pl1b_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   565, 0x1436,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_22_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   91,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   92,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_22_loop ),
};

const Sint32 pl1b_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   565, 0x1436,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_23_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_23_loop ),
};

/* own 24: pl1b_sp61 (24 + atck_level) */
const Sint32 pl1b_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  62,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   571,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   572,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  62,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   571,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   572,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  62,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   571,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   572,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_79[] = {
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   565, 0x1436,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_79_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   70,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_79_loop ),
};

const Sint32 pl1b_own_80[] = {
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   565, 0x1436,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_80_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   71,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   72,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567, 0x1025,  62,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,  63,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   570, 0x1025,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_80_loop ),
};

const Sint32 pl1b_own_81[] = {
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  62,   73,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   571,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   572,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_81_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_81_loop ),
};

const Sint32 pl1b_own_82[] = {
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  62,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   571,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   572,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_82_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_82_loop ),
};

/* own 54: pl1b_nage0 */
const Sint32 pl1b_own_54[] = {
	CG_FRAME(     8,          0,    0,    0,   647,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493, 0x300c,   9,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   494, 0x1005,   9,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   495,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_54_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_54_loop ),
};

/* own 55: pl1b_nage0 */
const Sint32 pl1b_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   648,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   649,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   650,     -1,   9,    0,   3,     3,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   651,     -1,   9,    0,   3,     4,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   652,     -1,   9,    0,   3,     5,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   653, 0x300b,   9,    0,   3,     6,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   654,     -1,   9,    0,   3,     7,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    1,   655,     -1,   9,    0,   3,     8,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   656, 0x1005,   9,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   657,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   658,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   659,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   660,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   575,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_55_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_55_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; own 56: pl1b_jnage0 */
const Sint32 pl1b_nml_58[] = {
	CG_FRAME(     3,          0,    0,    0,   667, 0x300a,   3,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   669,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   670,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   671,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   672,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   673,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
};

/* own 57: pl1b_jnage3 */
const Sint32 pl1b_own_57[] = {
	CG_FRAME(    16,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   681,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 58: pl1b_jnage6 */
const Sint32 pl1b_own_58[] = {
	CG_FRAME(     3,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_58_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_58_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl1b_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   645,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   646,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   646,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1b_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   648,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   649,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   649,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21 */
const Sint32 pl1b_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 57: pl_move21 */
const Sint32 pl1b_nml_57[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 19: pl1b_sp50 */
const Sint32 pl1b_own_19[] = {
	CG_FRAME(     8,          0,    0,    0,   256, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 20: pl1b_sp50 */
const Sint32 pl1b_own_20[] = {
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   342, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl1b_sp70 */
const Sint32 pl1b_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   606, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   606,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   607,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    1,    0,   608,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609, 0x143d,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_27_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   610, 0x302b,  28,   35,   0,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,  28,   35,   0,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_NEXT( pl1b_own_27_loop ),
};

/* own 28: pl1b_sp73 */
const Sint32 pl1b_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_28 ),
};

/* own 29: pl1b_sp73 */
const Sint32 pl1b_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   616,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_29_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   616,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_29_loop ),
};

/* own 30: pl1b_sp74, pl1b_sp75 */
const Sint32 pl1b_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_30_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   620,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_30_loop ),
};

/* own 31: pl1b_sp75 */
const Sint32 pl1b_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   624,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_31_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   624,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_31_loop ),
};

/* own 32: pl1b_sp76 */
const Sint32 pl1b_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   621,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   622,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   622,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_32_loop ),
};

/* own 33: pl1b_sp80 (33 + atck_level) */
const Sint32 pl1b_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x301b,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   577, 0x143d,   1,  104,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   578,     -1,   1,   46,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x301b,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   577, 0x143d,   1,  105,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   1,   94,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x301b,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   577, 0x143d,   1,  106,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   1,   47,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 72: pl1b_sp82 (72 + atck_level) */
const Sint32 pl1b_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,   583, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl1b_spb0 */
const Sint32 pl1b_own_59[] = {
	CG_FRAME(     3,          0,    0,    0,   173, 0x3028,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   576, 0x301b,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    1,    0,   577, 0x143d,   9,  107,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   1,   97,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     6,          0,    1,    1,   577, 0x143d,   9,  107,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,   1,   97,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 78: pl1b_spb2 */
const Sint32 pl1b_own_78[] = {
	CG_FRAME(     4,          0,    0,    0,   583, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 36: pl1b_sp90 (36 + atck_level) */
const Sint32 pl1b_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,    47 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,    48 ),
	CG_FRAME(     4,          0,    0,    0,   588, 0x301d,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,    49 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,    50 ),
};

const Sint32 pl1b_own_36_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,    51 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,    52 ),
	CG_FRAME(     4,          0,    0,    1,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,    51 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   591,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,    52 ),
	CG_NEXT( pl1b_own_36_loop ),
};

/* own 39: pl1b_sp92 (39 + atck_level) */
const Sint32 pl1b_own_39[] = {
	CG_FRAME(     1,          0,    0,    0,   592,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     6,          0,    0,    0,   592,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   593,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_39_loop ),
};

/* own 42: pl1b_sp91 (42 + atck_level) */
const Sint32 pl1b_own_42[] = {
	CG_FRAME(     6,          0,    0,    0,   645,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   646,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   645,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 45: pl1b_spa0 (45 + atck_level) */
const Sint32 pl1b_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   625,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50, FRAME_LOOP,    0,    1,   626,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_47_loop ),
};

const Sint32 pl1b_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   625,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   626,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   627,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_47_loop[] = {
	CG_FRAME(     4,          0,    1,    1,   628,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   630,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631, 0x301f,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   632,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   633,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
};

const Sint32 pl1b_own_47_loop_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   634,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    39,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   635,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_NEXT( pl1b_own_47_loop_loop ),
};

/* own 48: pl1b_spa3 (48 + atck_level) */
const Sint32 pl1b_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   636,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   638,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   639, 0x302d,   9,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   640,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_48_loop ),
};

/* own 51: pl1b_spa2 (51 + atck_level) */
const Sint32 pl1b_own_51[] = {
	CG_FRAME(     6,          0,    0,    0,   592,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   593,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_51_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_51_loop ),
};

const Sint32 pl1b_nml_31[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

const Sint32 *const pl1b_shot_tbl[] = {
	pl1b_shot_00, pl1b_shot_00, pl1b_shot_00, pl1b_shot_03, pl1b_shot_03, pl1b_shot_03,
	pl1b_shot_06, pl1b_shot_07, pl1b_shot_08, pl1b_shot_09, pl1b_shot_10, 0,
};

const Sint32 pl1b_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    73,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_shot_00_loop ),
};

const Sint32 pl1b_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x00006004,
};

const Sint32 pl1b_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x0000610c,
};

const Sint32 pl1b_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_06_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_shot_06_loop ),
};

const Sint32 pl1b_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_07_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_shot_07_loop ),
};

const Sint32 pl1b_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_08_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_shot_08_loop ),
};

const Sint32 pl1b_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_03_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    18,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_shot_03_loop ),
};

const Sint32 pl1b_shot_09[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_10[] = {
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl1b_nml_71[] = {
	CG_FRAME(     2,          0,    4,    0,   411,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   412,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   413, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  31,  111,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   415,     -1,  31,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    8,    0,   416,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   417,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   418,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   419,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   420,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl1b_nml_72[] = {
	CG_FRAME(     2,          0,    0,    0,   492,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493, 0x1224,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,  30,  112,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  30,  112,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   492,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl1b_ef_tbl[] = {
	pl1b_ef_00, pl1b_ef_00, pl1b_ef_02, pl1b_ef_03, pl1b_ef_04, pl1b_ef_05,
	pl1b_ef_06, pl1b_ef_07, pl1b_ef_08, pl1b_ef_09, pl1b_ef_10, pl1b_ef_11,
	pl1b_ef_12, pl1b_ef_13, pl1b_ef_14, pl1b_ef_15, pl1b_ef_16, pl1b_ef_17,
	pl1b_ef_18, pl1b_ef_19, pl1b_ef_20, pl1b_ef_21, pl1b_ef_22, pl1b_ef_23,
	pl1b_ef_24, pl1b_ef_25, pl1b_ef_26, pl1b_ef_27, pl1b_ef_28, pl1b_ef_29,
	pl1b_ef_30, pl1b_ef_31, pl1b_ef_32, pl1b_ef_33, pl1b_ef_34, pl1b_ef_35,
	pl1b_ef_36, pl1b_ef_37, pl1b_ef_38, pl1b_ef_39, pl1b_ef_40, pl1b_ef_41,
	pl1b_ef_42, pl1b_ef_43, pl1b_ef_44, pl1b_ef_45, pl1b_ef_46, pl1b_ef_47,
	pl1b_ef_48, pl1b_ef_49, pl1b_ef_50, pl1b_ef_51, pl1b_ef_52, pl1b_ef_53,
	pl1b_ef_54, pl1b_ef_55, pl1b_ef_56, 0,
};

const Sint32 pl1b_ef_54[] = {
	CG_EF_FRAME(     1,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,     5,     -1 ),
	CG_NEXT( pl1b_ef_54 ),
};

const Sint32 pl1b_ef_55[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    60,     -1 ),
	CG_NEXT( pl1b_ef_55 ),
};

const Sint32 pl1b_ef_00[] = {
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   2,    0,   0,     0,  57,     1,  -1,      255,     2,      0,    0,     0 ),
	0xffff013a,
	0x00008002,
	0xffff013b,
	0x00006b44,
};

const Sint32 pl1b_ef_02[] = {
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
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1b_ef_03[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   661,     -1 ),
};

const Sint32 pl1b_ef_04[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   662,     -1 ),
};

const Sint32 pl1b_ef_05[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   663,     -1 ),
};

const Sint32 pl1b_ef_06[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   664,     -1 ),
};

const Sint32 pl1b_ef_07[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   665,     -1 ),
};

const Sint32 pl1b_ef_08[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   666,     -1 ),
};

const Sint32 pl1b_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl1b_ef_10[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    86,     -1 ),
	CG_NEXT( pl1b_ef_10 ),
};

const Sint32 pl1b_ef_11[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl1b_ef_12[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl1b_ef_13[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   113,     -1 ),
};

const Sint32 pl1b_ef_14[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   116,     -1 ),
};

const Sint32 pl1b_ef_15[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   119,     -1 ),
};

const Sint32 pl1b_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    24,     -1 ),
};

const Sint32 pl1b_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl1b_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    26,     -1 ),
};

const Sint32 pl1b_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    27,     -1 ),
};

const Sint32 pl1b_ef_20[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    86,     -1 ),
};

const Sint32 pl1b_ef_21[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   707,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   708,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   709,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   710,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   711,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   712,     -1 ),
	CG_NEXT( pl1b_ef_21 ),
};

const Sint32 pl1b_ef_22[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   713,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   714,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   715,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   716,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   717,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   718,     -1 ),
	CG_NEXT( pl1b_ef_22 ),
};

const Sint32 pl1b_ef_23[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   719,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   720,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   721,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   722,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   723,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   724,     -1 ),
	CG_NEXT( pl1b_ef_23 ),
};

const Sint32 pl1b_ef_24[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   725,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   726,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   727,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   728,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   729,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   730,     -1 ),
	CG_NEXT( pl1b_ef_24 ),
};

const Sint32 pl1b_ef_25[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   731,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   732,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   733,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   734,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   735,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   736,     -1 ),
	CG_NEXT( pl1b_ef_25 ),
};

const Sint32 pl1b_ef_26[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   737,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   738,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   739,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   740,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   741,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   742,     -1 ),
	CG_NEXT( pl1b_ef_26 ),
};

const Sint32 pl1b_ef_27[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   871,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   878,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   873,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   874,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   875,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   876,     -1 ),
	CG_NEXT( pl1b_ef_27 ),
};

const Sint32 pl1b_ef_28[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   883,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   890,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   885,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   886,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   887,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   888,     -1 ),
	CG_NEXT( pl1b_ef_28 ),
};

const Sint32 pl1b_ef_29[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   895,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   902,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   897,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   898,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   899,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   900,     -1 ),
	CG_NEXT( pl1b_ef_29 ),
};

const Sint32 pl1b_ef_30[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   907,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   914,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   909,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   910,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   911,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   912,     -1 ),
	CG_NEXT( pl1b_ef_30 ),
};

const Sint32 pl1b_ef_31[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   919,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   926,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   921,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   922,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   923,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   924,     -1 ),
	CG_NEXT( pl1b_ef_31 ),
};

const Sint32 pl1b_ef_32[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   931,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   938,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   933,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   934,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   935,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   936,     -1 ),
	CG_NEXT( pl1b_ef_32 ),
};

const Sint32 pl1b_ef_33[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   743,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   744,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   745,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   746,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   747,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   748,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   749,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   750,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   751,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   752,     -1 ),
};

const Sint32 pl1b_ef_34[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   762,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   761,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   760,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   759,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   758,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   757,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   756,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   755,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   754,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   753,     -1 ),
};

const Sint32 pl1b_ef_35[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   763,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   764,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   765,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   766,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   767,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   768,     -1 ),
	CG_NEXT( pl1b_ef_35 ),
};

const Sint32 pl1b_ef_36[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   769,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   770,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   772,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   774,     -1 ),
	CG_NEXT( pl1b_ef_36 ),
};

const Sint32 pl1b_ef_37[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   775,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   776,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   777,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   778,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   779,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   780,     -1 ),
	CG_NEXT( pl1b_ef_37 ),
};

const Sint32 pl1b_ef_38[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   782,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   783,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   785,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   786,     -1 ),
	CG_NEXT( pl1b_ef_38 ),
};

const Sint32 pl1b_ef_39[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   787,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   788,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   789,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   790,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   791,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   792,     -1 ),
	CG_NEXT( pl1b_ef_39 ),
};

const Sint32 pl1b_ef_40[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   793,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   795,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   796,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   797,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   798,     -1 ),
	CG_NEXT( pl1b_ef_40 ),
};

const Sint32 pl1b_ef_41[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   799,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   800,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   801,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   802,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   803,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   804,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   805,     -1 ),
	CG_NEXT( pl1b_ef_41 ),
};

const Sint32 pl1b_ef_42[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   811,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   812,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   813,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   814,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   815,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   816,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   817,     -1 ),
	CG_NEXT( pl1b_ef_42 ),
};

const Sint32 pl1b_ef_43[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   823,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   824,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   825,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   826,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   827,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   828,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   829,     -1 ),
	CG_NEXT( pl1b_ef_43 ),
};

const Sint32 pl1b_ef_44[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   835,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   836,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   837,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   838,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   839,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   840,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   841,     -1 ),
	CG_NEXT( pl1b_ef_44 ),
};

const Sint32 pl1b_ef_45[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   847,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   848,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   849,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   850,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   851,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   852,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   853,     -1 ),
	CG_NEXT( pl1b_ef_45 ),
};

const Sint32 pl1b_ef_46[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   859,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   860,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   861,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   862,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   863,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   864,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   865,     -1 ),
	CG_NEXT( pl1b_ef_46 ),
};

const Sint32 pl1b_ef_47[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   595,     -1 ),
};

const Sint32 pl1b_ef_48[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   596,     -1 ),
};

const Sint32 pl1b_ef_49[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   597,     -1 ),
};

const Sint32 pl1b_ef_50[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   598,     -1 ),
};

const Sint32 pl1b_ef_51[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   599,     -1 ),
};

const Sint32 pl1b_ef_52[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   600,     -1 ),
};

const Sint32 pl1b_ef_53[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   601,     -1 ),
};

const Sint32 pl1b_ef_56[] = {
	CG_FRAME(     1,          0,    0,    0,    43,     -1,   1,    0,   0,     0,  44,     0,  -1,      255,     1,      0,    0,     0 ),
	CG_FRAME(    45,          0,   -1,   -1,     1, 0x0000,  46,    0, 255,    -1,   1,     0,   0,        0,    47,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   1,    0,   0,     0,  49,     0,  -1,      255,     1,      0,    0,     0 ),
	CG_FRAME(    50,          0,   -1,   -1,     1, 0x0000,  51,    0, 255,    -1,   1,     0,   0,        0,    52,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   1,  128,   0,     0,  54,     0,  -1,      255,   252,    115,    0,     0 ),
};

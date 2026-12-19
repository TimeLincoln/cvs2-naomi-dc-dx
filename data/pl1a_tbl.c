/* Vice (fighter 26): the animations, PL1A_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl1a_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl1a_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl1a.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl1a_GROUP_tbl     a group's animations
   pl1a_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl1a_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl1a_shot_NN, pl1a_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl1a_unused_NN     frames that nothing reaches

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

extern const Sint32 pl1a_nml_00[], pl1a_nml_01[], pl1a_nml_02[], pl1a_nml_03[], pl1a_nml_04[], pl1a_nml_05[],
	pl1a_nml_06[], pl1a_nml_06_loop[], pl1a_nml_07[], pl1a_nml_08[], pl1a_nml_09[], pl1a_nml_09_loop[],
	pl1a_nml_10[], pl1a_nml_11[], pl1a_nml_12[], pl1a_nml_12_loop[], pl1a_nml_13[], pl1a_nml_14[],
	pl1a_nml_15[], pl1a_nml_15_loop[], pl1a_nml_16[], pl1a_nml_16_loop[], pl1a_nml_17[], pl1a_nml_17_loop[],
	pl1a_own_20[], pl1a_own_20_loop[], pl1a_nml_18[], pl1a_nml_51[], pl1a_nml_51_loop[], pl1a_nml_62[],
	pl1a_nml_62_loop[], pl1a_nml_32[], pl1a_nml_37[], pl1a_nml_34[], pl1a_nml_35[], pl1a_nml_38[],
	pl1a_nml_33[], pl1a_nml_21[], pl1a_nml_22[], pl1a_nml_23[], pl1a_nml_23_loop[], pl1a_nml_24[],
	pl1a_nml_25[], pl1a_nml_26[], pl1a_nml_26_loop[], pl1a_nml_27[], pl1a_nml_28[], pl1a_nml_29[],
	pl1a_nml_29_loop[], pl1a_nml_64[], pl1a_nml_65[], pl1a_nml_66[], pl1a_nml_69[], pl1a_nml_69_loop[],
	pl1a_nml_70[], pl1a_nml_67[], pl1a_nml_67_loop[], pl1a_nml_68[], pl1a_nml_30[], pl1a_nml_30_loop[],
	pl1a_nml_31[], pl1a_nml_31_loop[], pl1a_nml_39[], pl1a_nml_39_loop[], pl1a_nml_40[], pl1a_nml_36[],
	pl1a_nml_85[], pl1a_nml_82[], pl1a_nml_83[], pl1a_nml_84[], pl1a_nml_44[], pl1a_nml_44_loop[],
	pl1a_nml_45[], pl1a_nml_45_loop[], pl1a_nml_42[], pl1a_nml_42_loop[], pl1a_dm_00[], pl1a_dm_01[],
	pl1a_dm_01_loop[], pl1a_dm_02[], pl1a_dm_02_loop[], pl1a_dm_03[], pl1a_dm_03_loop[], pl1a_dm_04[],
	pl1a_dm_04_loop[], pl1a_dm_05[], pl1a_dm_05_loop[], pl1a_dm_06[], pl1a_dm_06_loop[], pl1a_dm_07[],
	pl1a_dm_07_loop[], pl1a_dm_08[], pl1a_dm_08_loop[], pl1a_dm_09[], pl1a_dm_09_loop[], pl1a_dm_34[],
	pl1a_dm_19[], pl1a_dm_19_loop[], pl1a_dm_20[], pl1a_dm_20_loop[], pl1a_dm_21[], pl1a_dm_22[], pl1a_dm_27[],
	pl1a_dm_32[], pl1a_dm_32_loop[], pl1a_dm_33[], pl1a_dm_33_loop[], pl1a_nml_61[], pl1a_nml_52[],
	pl1a_dm_44[], pl1a_dm_35[], pl1a_dm_45[], pl1a_dm_23[], pl1a_dm_23_loop[], pl1a_dm_46[], pl1a_dm_46_loop[],
	pl1a_dm_36[], pl1a_dm_37[], pl1a_dm_39[], pl1a_dm_41[], pl1a_dm_42[], pl1a_dm_24[], pl1a_dm_24_loop[],
	pl1a_dm_26[], pl1a_dm_25[], pl1a_dm_25_loop[], pl1a_dm_47[], pl1a_dm_47_loop[], pl1a_dm_48[],
	pl1a_dm_48_loop[], pl1a_own_00[], pl1a_own_00_loop[], pl1a_own_01[], pl1a_own_01_loop[], pl1a_own_02[],
	pl1a_own_02_loop[], pl1a_own_03[], pl1a_own_06[], pl1a_own_06_loop[], pl1a_own_07[], pl1a_own_07_loop[],
	pl1a_own_08[], pl1a_own_08_loop[], pl1a_own_09[], pl1a_own_12[], pl1a_nml_54[], pl1a_nml_55[],
	pl1a_nml_56[], pl1a_own_77[], pl1a_own_77_loop[], pl1a_own_78[], pl1a_own_78_loop[], pl1a_own_15[],
	pl1a_own_85[], pl1a_own_27[], pl1a_own_30[], pl1a_own_30_loop[], pl1a_own_33[], pl1a_own_38[],
	pl1a_own_39[], pl1a_own_40[], pl1a_own_41[], pl1a_own_42[], pl1a_own_42_loop[], pl1a_own_87[],
	pl1a_own_87_loop[], pl1a_own_88[], pl1a_own_36[], pl1a_own_37[], pl1a_own_73[], pl1a_own_73_loop[],
	pl1a_own_74[], pl1a_own_74_loop[], pl1a_own_75[], pl1a_own_76[], pl1a_unused_00[], pl1a_own_89[],
	pl1a_own_90[], pl1a_own_52[], pl1a_own_52_loop[], pl1a_own_53[], pl1a_own_53_loop[], pl1a_own_54[],
	pl1a_own_55[], pl1a_own_56[], pl1a_own_57[], pl1a_own_58[], pl1a_own_59[], pl1a_own_60[], pl1a_own_61[],
	pl1a_own_62[], pl1a_own_63[], pl1a_own_16[], pl1a_own_17[], pl1a_own_18[], pl1a_own_19[], pl1a_own_79[],
	pl1a_own_79_loop[], pl1a_own_21[], pl1a_own_21_loop[], pl1a_own_22[], pl1a_own_22_loop[], pl1a_own_23[],
	pl1a_own_23_loop[], pl1a_own_24[], pl1a_own_24_loop[], pl1a_own_43[], pl1a_own_44[], pl1a_own_45[],
	pl1a_own_64[], pl1a_own_65[], pl1a_own_66[], pl1a_own_46[], pl1a_own_46_loop[], pl1a_own_49[],
	pl1a_own_49_loop[], pl1a_atck_00[], pl1a_atck_01[], pl1a_atck_06[], pl1a_atck_08[], pl1a_atck_09[],
	pl1a_atck_04[], pl1a_atck_02[], pl1a_atck_03[], pl1a_atck_05[], pl1a_atck_10[], pl1a_atck_11[],
	pl1a_atck_12[], pl1a_atck_13[], pl1a_atck_14[], pl1a_atck_15[], pl1a_atck_16[], pl1a_atck_17[],
	pl1a_atck_18[], pl1a_atck_19[], pl1a_atck_20[], pl1a_atck_21[], pl1a_atck_22[], pl1a_atck_23[],
	pl1a_nml_50[], pl1a_nml_71[], pl1a_nml_72[], pl1a_ef_00[], pl1a_ef_02[], pl1a_ef_03[], pl1a_ef_04[],
	pl1a_ef_05[], pl1a_ef_06[], pl1a_ef_07[], pl1a_ef_08[], pl1a_ef_09[], pl1a_ef_10[], pl1a_ef_11[],
	pl1a_ef_12[], pl1a_ef_13[], pl1a_ef_14[], pl1a_ef_15[], pl1a_ef_17[], pl1a_ef_18[], pl1a_ef_19[],
	pl1a_ef_20[], pl1a_ef_21[], pl1a_ef_22[], pl1a_ef_23[], pl1a_ef_24[], pl1a_ef_25[], pl1a_ef_26[],
	pl1a_ef_27[], pl1a_ef_28[], pl1a_ef_29[], pl1a_ef_30[], pl1a_ef_31[], pl1a_ef_32[], pl1a_ef_33[],
	pl1a_ef_34[], pl1a_ef_35[], pl1a_ef_36[], pl1a_ef_37[], pl1a_ef_37_loop[], pl1a_ef_38[], pl1a_ef_39[],
	pl1a_ef_40[], pl1a_ef_54[], pl1a_ef_55[], pl1a_ef_61[], pl1a_ef_62[], pl1a_ef_63[], pl1a_ef_43[],
	pl1a_ef_44[], pl1a_ef_45[], pl1a_ef_46[], pl1a_ef_47[], pl1a_ef_48[], pl1a_ef_49[], pl1a_ef_50[],
	pl1a_ef_51[], pl1a_ef_52[], pl1a_ef_53[], pl1a_shot_00[], pl1a_ef_56[], pl1a_ef_57[], pl1a_ef_58[],
	pl1a_ef_59[], pl1a_ef_60[];
extern const Sint32 *const pl1a_unk_04[], *const pl1a_nml_tbl[], *const pl1a_own_tbl[], *const pl1a_atck_tbl[],
	*const pl1a_dm_tbl[], *const pl1a_ef_tbl[], *const pl1a_shot_tbl[];
extern const Sint32 *const *const pl1a_grp_tbl[];
extern const void *const pl1a_char_head[];

const void *const pl1a_char_head[] = {
	pl1a_grp_tbl, pl1a_unk_04, pl1a_shot_tbl, pl1a_ef_tbl,
};

const Sint32 *const pl1a_unk_04[] = {
	pl1a_own_77, pl1a_own_78, pl1a_own_16, pl1a_own_17, pl1a_own_18, pl1a_own_30,
	pl1a_own_30, pl1a_own_33, pl1a_own_33, pl1a_own_37, pl1a_own_74, pl1a_own_41,
	pl1a_own_46, pl1a_own_46, pl1a_own_54, pl1a_own_55, pl1a_own_56, pl1a_own_57,
	pl1a_own_58, pl1a_own_59, pl1a_own_60, pl1a_own_61, 0,
};

const Sint32 *const *const pl1a_grp_tbl[] = {
	pl1a_nml_tbl, pl1a_dm_tbl, pl1a_own_tbl, pl1a_atck_tbl, pl1a_nml_tbl, pl1a_dm_tbl,
	pl1a_own_tbl, pl1a_atck_tbl, pl1a_nml_tbl, pl1a_dm_tbl, pl1a_own_tbl, pl1a_atck_tbl,
};

const Sint32 *const pl1a_nml_tbl[] = {
	pl1a_nml_00, pl1a_nml_01, pl1a_nml_02, pl1a_nml_03, pl1a_nml_04, pl1a_nml_05,
	pl1a_nml_06, pl1a_nml_07, pl1a_nml_08, pl1a_nml_09, pl1a_nml_10, pl1a_nml_11,
	pl1a_nml_12, pl1a_nml_13, pl1a_nml_14, pl1a_nml_15, pl1a_nml_16, pl1a_nml_17,
	pl1a_nml_18, pl1a_nml_18, pl1a_nml_18, pl1a_nml_21, pl1a_nml_22, pl1a_nml_23,
	pl1a_nml_24, pl1a_nml_25, pl1a_nml_26, pl1a_nml_27, pl1a_nml_28, pl1a_nml_29,
	pl1a_nml_30, pl1a_nml_31, pl1a_nml_32, pl1a_nml_33, pl1a_nml_34, pl1a_nml_35,
	pl1a_nml_36, pl1a_nml_37, pl1a_nml_38, pl1a_nml_39, pl1a_nml_40, pl1a_nml_02,
	pl1a_nml_42, pl1a_nml_42, pl1a_nml_44, pl1a_nml_45, pl1a_nml_44, pl1a_nml_45,
	pl1a_nml_44, pl1a_nml_45, pl1a_nml_50, pl1a_nml_51, pl1a_nml_52, pl1a_nml_52,
	pl1a_nml_54, pl1a_nml_55, pl1a_nml_56, pl1a_nml_56, pl1a_nml_50, pl1a_nml_50,
	pl1a_nml_00, pl1a_nml_61, pl1a_nml_62, pl1a_nml_00, pl1a_nml_64, pl1a_nml_65,
	pl1a_nml_66, pl1a_nml_67, pl1a_nml_68, pl1a_nml_69, pl1a_nml_70, pl1a_nml_71,
	pl1a_nml_72, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00,
	pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_82, pl1a_nml_83,
	pl1a_nml_84, pl1a_nml_85, 0,
};

const Sint32 *const pl1a_own_tbl[] = {
	pl1a_own_00, pl1a_own_01, pl1a_own_02, pl1a_own_03, pl1a_own_03, pl1a_own_03,
	pl1a_own_06, pl1a_own_07, pl1a_own_08, pl1a_own_09, pl1a_own_09, pl1a_own_09,
	pl1a_own_12, pl1a_own_12, pl1a_own_12, pl1a_own_15, pl1a_own_16, pl1a_own_17,
	pl1a_own_18, pl1a_own_19, pl1a_own_20, pl1a_own_21, pl1a_own_22, pl1a_own_23,
	pl1a_own_24, pl1a_own_24, pl1a_own_24, pl1a_own_27, pl1a_own_27, pl1a_own_27,
	pl1a_own_30, pl1a_own_30, pl1a_own_30, pl1a_own_33, pl1a_own_33, pl1a_own_33,
	pl1a_own_36, pl1a_own_37, pl1a_own_38, pl1a_own_39, pl1a_own_40, pl1a_own_41,
	pl1a_own_42, pl1a_own_43, pl1a_own_44, pl1a_own_45, pl1a_own_46, pl1a_own_46,
	pl1a_own_46, pl1a_own_49, pl1a_own_49, pl1a_own_49, pl1a_own_52, pl1a_own_53,
	pl1a_own_54, pl1a_own_55, pl1a_own_56, pl1a_own_57, pl1a_own_58, pl1a_own_59,
	pl1a_own_60, pl1a_own_61, pl1a_own_62, pl1a_own_63, pl1a_own_64, pl1a_own_65,
	pl1a_own_66, pl1a_own_46, pl1a_own_46, pl1a_own_46, pl1a_own_49, pl1a_own_49,
	pl1a_own_49, pl1a_own_73, pl1a_own_74, pl1a_own_75, pl1a_own_76, pl1a_own_77,
	pl1a_own_78, pl1a_own_79, pl1a_own_24, pl1a_own_73, pl1a_own_74, pl1a_own_75,
	pl1a_own_61, pl1a_own_85, pl1a_own_76, pl1a_own_87, pl1a_own_88, pl1a_own_89,
	pl1a_own_90, pl1a_nml_00, 0,
};

const Sint32 *const pl1a_atck_tbl[] = {
	pl1a_atck_00, pl1a_atck_01, pl1a_atck_02, pl1a_atck_03, pl1a_atck_04, pl1a_atck_05,
	pl1a_atck_06, pl1a_atck_06, pl1a_atck_08, pl1a_atck_09, pl1a_atck_10, pl1a_atck_11,
	pl1a_atck_12, pl1a_atck_13, pl1a_atck_14, pl1a_atck_15, pl1a_atck_16, pl1a_atck_17,
	pl1a_atck_18, pl1a_atck_19, pl1a_atck_20, pl1a_atck_21, pl1a_atck_22, pl1a_atck_23,
	pl1a_atck_18, pl1a_atck_19, pl1a_atck_20, pl1a_atck_21, pl1a_atck_22, pl1a_atck_23,
	0,
};

const Sint32 *const pl1a_dm_tbl[] = {
	pl1a_dm_00, pl1a_dm_01, pl1a_dm_02, pl1a_dm_03, pl1a_dm_04, pl1a_dm_05,
	pl1a_dm_06, pl1a_dm_07, pl1a_dm_08, pl1a_dm_09, pl1a_nml_21, pl1a_nml_22,
	pl1a_nml_23, pl1a_nml_24, pl1a_nml_25, pl1a_nml_26, pl1a_nml_27, pl1a_nml_28,
	pl1a_nml_29, pl1a_dm_19, pl1a_dm_20, pl1a_dm_21, pl1a_dm_22, pl1a_dm_23,
	pl1a_dm_24, pl1a_dm_25, pl1a_dm_26, pl1a_dm_27, pl1a_dm_19, pl1a_dm_21,
	pl1a_nml_30, pl1a_nml_31, pl1a_dm_32, pl1a_dm_33, pl1a_dm_34, pl1a_dm_35,
	pl1a_dm_36, pl1a_dm_37, pl1a_dm_37, pl1a_dm_39, pl1a_dm_39, pl1a_dm_41,
	pl1a_dm_42, pl1a_nml_52, pl1a_dm_44, pl1a_dm_45, pl1a_dm_46, pl1a_dm_47,
	pl1a_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl1a_win0, pl1a_appear01, pl1a_appear0c1, pl1a_appear0f1, pl1a_appear191, pl_init, pl_mv000,
   plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl1a_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1a_nml_01[] = {
	CG_FRAME(    12,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   116,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   117,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   118,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   119,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   120,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_01 ),
};

/* nml 2: pl1a_win2, pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1a_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl1a_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1a_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_06_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1a_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   171,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_09_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1a_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_12_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    2,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1a_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   176,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   177,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1a_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl1a_nml_17[] = {
	CG_FRAME(     1,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_17_loop ),
};

/* own 20: pl1a_sp38, pl1a_sp72, pl1a_sp75, pl1a_spc2, pl1a_spc5 */
const Sint32 pl1a_own_20[] = {
	CG_FRAME(     1,          0,    0,    0,   167, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_20_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1a_nml_18[] = {
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1a_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_51_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   166,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl1a_nml_62[] = {
	CG_FRAME(     3,          0,    0,    1,   776,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   777,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   778,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   779,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   780,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   781,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   782,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   169,     -1,  98,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1a_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl1a_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   192,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   193,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   190,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   191, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_37 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl1a_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl1a_nml_35[] = {
	CG_FRAME(     3,          0,    0,    0,   167, 0x1437,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 38: rate_run1 */
const Sint32 pl1a_nml_38[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1a_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1a_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1a_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1a_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1a_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1a_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   185,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1a_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   185,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl1a_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   318,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1a_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   318,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   317,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_29_loop ),
};

const Sint32 pl1a_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   316,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   318,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   317,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl1a_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_69_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_69_loop ),
};

/* nml 70: pl_mv112 */
const Sint32 pl1a_nml_70[] = {
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl1a_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   206,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_67_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   207,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   208,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_67_loop ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl1a_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   421,     -1,  11,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   421,     -1,  11,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   421,     -1,  11,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl1a_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   126,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   214,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   215,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   216,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl1a_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   227,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1a_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1a_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 36: pl1a_appear00 */
const Sint32 pl1a_nml_36[] = {
	CG_FRAME(     1,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   258, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 85: pl1a_appear0c0 */
const Sint32 pl1a_nml_85[] = {
	CG_FRAME(   112,          0,    5,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   48,   283, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 82: pl1a_appear0f0 */
const Sint32 pl1a_nml_82[] = {
	CG_FRAME(     1,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   45,   283, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 83: pl1a_appear190 */
const Sint32 pl1a_nml_83[] = {
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    47,          0,    0,    0,   287, 0xf002,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(   -80,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_84[] = {
	CG_FRAME(     4,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   220, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_44_loop ),
};

const Sint32 pl1a_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   274, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    58,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279, 0x1020,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1a_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_42_loop ),
};

const Sint32 pl1a_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   725,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   726,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   727,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   728,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   729,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   730,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   744,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   763,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   764,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   765,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   743,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   744,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   741,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   742,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   742,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   738,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_00 ),
};

const Sint32 pl1a_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   725,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_01_loop ),
};

const Sint32 pl1a_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   727,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   726,     -1,  17,    0,  22,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   725,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl1a_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   727,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   728,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   727,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   725,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_03_loop ),
};

const Sint32 pl1a_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   729,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   729,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_04_loop ),
};

const Sint32 pl1a_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   730,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   731,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   729,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1a_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   731,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   732,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   731,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   730,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   729,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_06_loop ),
};

const Sint32 pl1a_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   734,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   734,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_07_loop ),
};

const Sint32 pl1a_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   735,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   736,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   734,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_08_loop ),
};

const Sint32 pl1a_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   737,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   736,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   734,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_09_loop ),
};

const Sint32 pl1a_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   732,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl1a_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   744,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl1a_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   745,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl1a_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1a_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl1a_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   749,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1a_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   750,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1a_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   751,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   752,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1a_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   178,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_27 ),
};

const Sint32 pl1a_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   733,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   733,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_32_loop ),
};

const Sint32 pl1a_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   731,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   744,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   764,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   765,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   744,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   764,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   765,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   745,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl1a_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   746,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl1a_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl1a_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   320,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   321,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   323,     -1,  96,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl1a_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   185,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   237,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl1a_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   234,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   235,     -1,   2,    0,  22,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   2,    0,  22,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   177,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl1a_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   783,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   784,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   741,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   742,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_23_loop ),
};

const Sint32 pl1a_dm_46[] = {
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   740,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_46_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   178,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_46_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl1a_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   743,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl1a_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   744,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl1a_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   745,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl1a_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   746,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl1a_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   747,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl1a_dm_42 ),
};

const Sint32 pl1a_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   744,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   745,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   746,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   753,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   754,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   165,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1a_dm_26[] = {
	CG_FRAME(    14,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   758,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   759,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   760,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   761,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   762,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1a_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   170,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1a_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   772,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   773,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   774,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   775,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   740, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   751,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   752,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   178,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   170,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1a_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   772,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   773,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   774,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   775,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   740, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   751,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   752, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   178,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_48_loop ),
};

const Sint32 pl1a_own_00[] = {
	CG_FRAME(     5,          0,    0,    0,   498,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   500, 0x301a,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   501,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  62,   25,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  62,   27,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  62,   26,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
};

const Sint32 pl1a_own_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  62,   25,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  62,   27,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  62,   26,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_NEXT( pl1a_own_00_loop ),
};

const Sint32 pl1a_own_01[] = {
	CG_FRAME(     5,          0,    0,    0,   498,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   500, 0x301a,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   501,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  62,   89,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  62,   91,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  62,   90,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
};

const Sint32 pl1a_own_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   503,     -1,  62,   89,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  62,   91,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  62,   90,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_NEXT( pl1a_own_01_loop ),
};

const Sint32 pl1a_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   511,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   512, 0x143a,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   513, 0x3008,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   516, 0x3028,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   502, 0x301a,  62,   28,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504,     -1,  62,   30,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503,     -1,  62,   29,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
};

const Sint32 pl1a_own_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   505,     -1,  62,   28,   0,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   504,     -1,  62,   30,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   503,     -1,  62,   29,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   504, 0x3028,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_NEXT( pl1a_own_02_loop ),
};

/* own 3: pl1a_sp03 (3 + atck_level) */
const Sint32 pl1a_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl1a_sp10 (6 + atck_level) */
const Sint32 pl1a_own_06[] = {
	CG_FRAME(     3,          0,    0,    1,   440, 0x301e,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   441, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  69,   31,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   33,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   32,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

const Sint32 pl1a_own_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   517,     -1,  69,   31,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   33,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   32,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_NEXT( pl1a_own_06_loop ),
};

const Sint32 pl1a_own_07[] = {
	CG_FRAME(     4,          0,    0,    1,   440, 0x301e,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   441, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  69,   92,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,    0,    0,   518, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   94,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     1,          0,    0,    0,   517, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   93,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   519, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

const Sint32 pl1a_own_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   517,     -1,  69,   92,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     1,          0,    0,    0,   518, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   94,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     1,          0,    0,    0,   517, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   93,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   519, 0x3028,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_NEXT( pl1a_own_07_loop ),
};

const Sint32 pl1a_own_08[] = {
	CG_FRAME(     5,          0,    0,    1,   440, 0x301e,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   441, 0x3028,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  69,   34,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x3028,  69,   35,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   36,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x3028,  69,   34,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   35,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x3028,  69,   36,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
};

const Sint32 pl1a_own_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   517,     -1,  69,   34,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x3028,  69,   35,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  69,   36,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517, 0x3028,  69,   34,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  69,   35,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   519, 0x3028,  69,   36,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_NEXT( pl1a_own_08_loop ),
};

const Sint32 pl1a_own_09[] = {
	CG_FRAME(     2,          0,    0,    1,   443,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   444,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   445,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   446,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* own 12: pl1a_sp12 (12 + atck_level) */
const Sint32 pl1a_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   167, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1a_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1a_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl1a_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 77: pl1a_nage0 */
const Sint32 pl1a_own_77[] = {
	CG_FRAME(     4,          0,    0,    0,   707,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   708,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   709,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   710,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   711, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   711,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   712, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   713,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   714,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   715,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
};

const Sint32 pl1a_own_77_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_77_loop ),
};

/* own 78: pl1a_nage0 */
const Sint32 pl1a_own_78[] = {
	CG_FRAME(     4,          0,    0,    0,   716,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   722, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   723,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   724,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
};

const Sint32 pl1a_own_78_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_78_loop ),
};

/* own 15: pl1a_sp20 */
const Sint32 pl1a_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   238, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   243,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   244,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   245,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   247, 0x3012,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_85[] = {
	CG_FRAME(     6,          0,    0,    0,   238, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   243,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   244,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   245,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   247,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl1a_sp50 (27 + atck_level), pl1a_sp71 */
const Sint32 pl1a_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl1a_sp51 (30 + atck_level) */
const Sint32 pl1a_own_30[] = {
	CG_FRAME(     1,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    49,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    49,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    50,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    52,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   525, 0x3019,   1,    0,   3,     0,   0,     0,   0,        0,    53,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    54,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
};

const Sint32 pl1a_own_30_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   527, 0x1430,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    70,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    70,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    70,      0,    0,     0 ),
	CG_NEXT( pl1a_own_30_loop ),
};

/* own 33: pl1a_sp53 (33 + atck_level) */
const Sint32 pl1a_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   528, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 38: pl1a_sp80 (38 + atck_level) */
const Sint32 pl1a_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   534,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   537, 0x3009,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   538,     -1,  83,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   539, 0x3029,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   540,     -1,  84,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   541,     -1,  85,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   541,     -1,  85,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   534,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   537, 0x3009,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   538,     -1,  83,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   539, 0x3029,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   540,     -1,  84,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   541,     -1,  85,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   541,     -1,  85,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   534,     -1,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   537, 0x3009,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   538,     -1,  83,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   539, 0x3029,  84,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   540,     -1,  84,  103,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   541,     -1,  85,  104,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   541,     -1,  85,  104,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl1a_sp81 */
const Sint32 pl1a_own_41[] = {
	CG_FRAME(     3,          0,    0,    0,   548, 0x1002,   1,    0,   0,     0,   0,     0,   0,        0,    58,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   549,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    59,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    60,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    61,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    62,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   553, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,    63,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   335,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 42: pl1a_sp81 */
const Sint32 pl1a_own_42[] = {
	CG_FRAME(     3,          0,    0,    0,   542,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   546,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_42_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_87[] = {
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   691,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   49,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   50,    0,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   51,    0,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   52,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   53,    0,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_87_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_87_loop ),
};

const Sint32 pl1a_own_88[] = {
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   43,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   44,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   45,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   46,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 36: pl1a_sp60 */
const Sint32 pl1a_own_36[] = {
	CG_FRAME(     1,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 37: pl1a_sp61 */
const Sint32 pl1a_own_37[] = {
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,   56,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     5,          0,   57,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     6,          0,   58,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     5,          0,   59,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     2,          0,   60,    3,   563, 0x301b,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    82,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 73: pl1a_spc0 */
const Sint32 pl1a_own_73[] = {
	CG_FRAME(     2,          0,    0,    1,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   583, 0x143c,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_73_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   583,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_73_loop ),
};

/* own 74: pl1a_spc1 */
const Sint32 pl1a_own_74[] = {
	CG_FRAME(     3,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   104,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   105,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   106,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,   107,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   664,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   108,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   109,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   110,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   111,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   112,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   680, 0x301d,   1,    0,   3,     0,   0,     0,   0,        0,   113,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   681, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   681, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   663,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   687,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   33,    0,   688,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   33,    0,   689,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   690,     -1,   0,    0,   3,     0,   0,     0,   0,        0,   103,      0,    0,     0 ),
};

const Sint32 pl1a_own_74_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   690,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_74_loop ),
};

/* own 75: pl1a_spc1 */
const Sint32 pl1a_own_75[] = {
	CG_FRAME(     2,          0,    0,    0,   596,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   584,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   160,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* own 76: pl1a_spc4 */
const Sint32 pl1a_own_76[] = {
	CG_FRAME(     4,          0,   32,   16,   663,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,   16,   687,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   687,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   688,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   169,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,   32,   16,   663,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   687,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   688,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   689,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   169,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_89[] = {
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_90[] = {
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 52: pl1a_sp74, pl1a_spa0 */
const Sint32 pl1a_own_52[] = {
	CG_FRAME(     4,          0,    0,    1,   686, 0x3020,   9,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    2,   686,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    89,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   259,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    90,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   260,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    90,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   261,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    91,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   262,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    92,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    1,   691, 0x143c,   9,    0,   3,     0,   0,     0,   0,        0,    93,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   692,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   693,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    95,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   694,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    96,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   695,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    97,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   696,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    98,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    99,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_52_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   166,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_52_loop ),
};

/* own 53: pl1a_spa4 */
const Sint32 pl1a_own_53[] = {
	CG_FRAME(     5,          0,    0,    0,   201, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_53_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_53_loop ),
};

/* own 54: pl1a_spa4 (54 + atck_level) */
const Sint32 pl1a_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
};

const Sint32 pl1a_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
};

const Sint32 pl1a_own_56[] = {
	CG_FRAME(     3,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    88,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    72,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    73,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    74,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    75,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    76,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    77,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   564, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
};

/* own 57: pl1a_spa6 */
const Sint32 pl1a_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    89,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    90,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    91,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    92,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    50,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    52,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   525,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    53,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    54,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   529, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    93,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 58: pl1a_spa7 (58 + atck_level) */
const Sint32 pl1a_own_58[] = {
	CG_FRAME(     1,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   43,    3,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     1,          0,   44,    0,   586, 0x3018,   1,    0,   3,     0,   0,     0,   0,        0,    95,      0,    0,     0 ),
	CG_FRAME(     1,          0,   45,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    96,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    99,      0,    0,     0 ),
};

const Sint32 pl1a_own_59[] = {
	CG_FRAME(     1,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   43,    3,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     1,          0,   44,    0,   586, 0x3018,   1,    0,   3,     0,   0,     0,   0,        0,    95,      0,    0,     0 ),
	CG_FRAME(     1,          0,   45,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    96,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    99,      0,    0,     0 ),
};

const Sint32 pl1a_own_60[] = {
	CG_FRAME(     1,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   583,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   585,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   48,    3,   691, 0x3018,   1,    0,   3,     0,   0,     0,   0,        0,    81,      0,    0,     0 ),
	CG_FRAME(     2,          0,   49,    3,   692, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    69,      0,    0,     0 ),
	CG_FRAME(     2,          0,   50,    3,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    39,      0,    0,     0 ),
	CG_FRAME(     2,          0,   51,    3,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     2,          0,   52,    3,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    84,      0,    0,     0 ),
	CG_FRAME(     2,          0,   53,    3,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    85,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    99,      0,    0,     0 ),
};

/* own 61: pl1a_spaa (61 + atck_level) */
const Sint32 pl1a_own_61[] = {
	CG_FRAME(     1,          0,    0,    0,   564, 0x1051,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   564, 0x1435,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_62[] = {
	CG_FRAME(     1,          0,    0,    0,   564, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   564, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_63[] = {
	CG_FRAME(     1,          0,    0,    0,   564, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   564, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 16: pl1a_sp30 (16 + atck_level) */
const Sint32 pl1a_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   174, 0x301f,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   659,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    83,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   661,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   676, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   681, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   681, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   691, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   691, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   174, 0x301f,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   659,     -1,   9,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   661,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   676, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   681, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   681, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   691, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   691, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   174, 0x301f,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   659,     -1,   9,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   661,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   668, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   668, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   676, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   663, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   681, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   681, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   691, 0x143c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   691, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   693,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   694,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   695,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 19: pl1a_sp33 */
const Sint32 pl1a_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   174, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   663, 0x1025,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,   16,   687,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   687,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   688,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 79: pl1a_spd0 */
const Sint32 pl1a_own_79[] = {
	CG_FRAME(     2,          0,    0,    1,   597,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   598,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   599, 0x301c,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600, 0x143c,  72,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   601,     -1,  73,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,  73,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_79_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,  73,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_79_loop ),
};

/* own 21: pl1a_sp40 (21 + atck_level) */
const Sint32 pl1a_own_21[] = {
	CG_FRAME(     3,          0,    0,    1,   597,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   598,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   599, 0x301c,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600, 0x143c,  72,  117,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   601,     -1,  73,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,  73,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_21_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,  73,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_21_loop ),
};

const Sint32 pl1a_own_22[] = {
	CG_FRAME(     3,          0,    0,    1,   597,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   598,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   599, 0x301c,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   600, 0x143c,  72,  118,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   601,     -1,  73,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,  73,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_22_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,  73,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_22_loop ),
};

const Sint32 pl1a_own_23[] = {
	CG_FRAME(     2,          0,    0,    1,   597,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   598,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   599, 0x301c,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   600, 0x143c,  72,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   601,     -1,  73,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,  73,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_23_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,  73,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_23_loop ),
};

/* own 24: pl1a_sp41 (24 + atck_level); own 25: pl1a_sp70; own 26: pl1a_sp71; own 80: pl1a_spd1 */
const Sint32 pl1a_own_24[] = {
	CG_FRAME(     8,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_24_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_24_loop ),
};

/* own 43: pl1a_sp90 (43 + atck_level) */
const Sint32 pl1a_own_43[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 64: pl1a_spb0 (64 + atck_level) */
const Sint32 pl1a_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,  122,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,  122,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_66[] = {
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   640, 0x3009,  90,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   641, 0x3029,  91,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   642,     -1,  92,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  93,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   644,     -1,  93,  123,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   644,     -1,  93,  123,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 46: pl1a_sp91 (46 + atck_level); own 67: pl1a_spb1 (67 + atck_level) */
const Sint32 pl1a_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   652, 0x1002,   0,    0,   3,     0,   0,     0,   0,        0,    64,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   653, 0x300b,   0,    0,   3,     0,   0,     0,   0,        0,    71,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   653, 0x1434,   0,    0,   3,     0,   0,     0,   0,        0,    71,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   653, 0x1005,   0,    0,   3,     0,   0,     0,   0,        0,    65,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   654,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    66,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    67,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    68,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   657,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    68,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   658,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   28,    2,   335,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_46_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   106,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_46_loop ),
};

/* own 49: pl1a_sp91 (49 + atck_level); own 70: pl1a_spb1 (70 + atck_level) */
const Sint32 pl1a_own_49[] = {
	CG_FRAME(     5,          0,    0,    0,   645,     -1,  94,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   646,     -1,  94,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   647,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   648,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   649,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   650,     -1,  95,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   651,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_49_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_49_loop ),
};

const Sint32 pl1a_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   325, 0x1120,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   326,     -1,  28,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   327,     -1,  28,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   360,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   360,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   357, 0x1120,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   358,     -1, 100,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   359,     -1, 100,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   360,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   360,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_06[] = {
	CG_FRAME(     3,       0x0e,    0,    0,   336, 0x1123, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1, 107,  115,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1, 107,  115,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340, 0x1123, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1, 108,  116,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1, 108,  116,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1, 106,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   344,     -1, 106,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1, 106,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   456, 0x1224,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  36,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   458,     -1,  36,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   470, 0x1224,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  37,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,  37,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   473,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329, 0x1322,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  31,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  31,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,  31,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_02[] = {
	CG_FRAME(     3,          4,    0,    0,   447,     -1,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   448, 0x1221,  99,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  99,  111,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  99,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,  99,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  99,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   462,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464, 0x1221,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  34,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  34,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  34,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   469,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_05[] = {
	CG_FRAME(     2,          0,  -11,    0,   362,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   -4,    0,   363,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   -3,    0,   364,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   365,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   17,    0,   366,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   47,    0,   367, 0x1322, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   14,    0,   368,     -1, 102,  120,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369,     -1, 102,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   370,     -1, 102,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,  -25,    0,   372,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -21,    0,   373,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -15,    0,   374,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   376,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349, 0x1325,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,  40,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,  40,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352, 0x1025,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  41,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   382,     -1,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   383, 0x1325,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   384,     -1,  44,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385,     -1,  44,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   461,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   389, 0x1120,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   390,     -1,  46,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   391,     -1,  46,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   392,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   392,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   475,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   477,     -1, 103,  112,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   479,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   480,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   482,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   394,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   395,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396, 0x1322,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  49,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  50,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  50,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  50,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   401,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   402,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   403,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   406, 0x1123,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   407,     -1,  52,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   408,     -1,  52,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   409,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   410,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   411,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   483,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1, 104,  113,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1, 104,  113,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1, 104,  113,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   489,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   490,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413, 0x1325,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,  54,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   416,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   417,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   3,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1120,  57,   13,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  57,   13,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   13,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  57,   13,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   13,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  57,   13,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   433,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

const Sint32 pl1a_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   3,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1221,  57,   37,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  57,   37,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  57,   37,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   433,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

const Sint32 pl1a_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   427,     -1,  58,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428, 0x1322,  58,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  57,   15,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,  57,   15,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,  57,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,  57,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   433,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

const Sint32 pl1a_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   434, 0x1123,  58,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  59,   14,   4,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  59,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,  59,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  59,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,  59,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  59,   14,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   446,     -1,   3,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

const Sint32 pl1a_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   3,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492, 0x1224,   3,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1, 105,  114,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1, 105,    0,   3,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   3,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   496,     -1,   3,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   497,     -1,   3,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

const Sint32 pl1a_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   3,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441, 0x1325,   3,    0,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  60,   16,   4,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,  60,   16,   4,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,  60,   16,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   445,     -1,  60,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   446,     -1,   3,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl1a_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl1a_nml_71[] = {
	CG_FRAME(     2,          0,  -11,    0,   362,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   -4,    0,   363,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   -3,    0,   364,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   365,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   17,    0,   366,     -1, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   47,    0,   367, 0x1322, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   14,    0,   368,     -1, 102,  124,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369,     -1, 102,  124,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   370,     -1, 102,  124,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,  -25,    0,   372,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -21,    0,   373,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -15,    0,   374,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   376,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl1a_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   456, 0x1224,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  36,  125,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   458,     -1,  36,  125,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   461,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl1a_ef_tbl[] = {
	pl1a_ef_00, pl1a_ef_00, pl1a_ef_02, pl1a_ef_03, pl1a_ef_04, pl1a_ef_05,
	pl1a_ef_06, pl1a_ef_07, pl1a_ef_08, pl1a_ef_09, pl1a_ef_10, pl1a_ef_11,
	pl1a_ef_12, pl1a_ef_13, pl1a_ef_14, pl1a_ef_15, pl1a_ef_00, pl1a_ef_17,
	pl1a_ef_18, pl1a_ef_19, pl1a_ef_20, pl1a_ef_21, pl1a_ef_22, pl1a_ef_23,
	pl1a_ef_24, pl1a_ef_25, pl1a_ef_26, pl1a_ef_27, pl1a_ef_28, pl1a_ef_29,
	pl1a_ef_30, pl1a_ef_31, pl1a_ef_32, pl1a_ef_33, pl1a_ef_34, pl1a_ef_35,
	pl1a_ef_36, pl1a_ef_37, pl1a_ef_38, pl1a_ef_39, pl1a_ef_40, pl1a_ef_34,
	pl1a_ef_39, pl1a_ef_43, pl1a_ef_44, pl1a_ef_45, pl1a_ef_46, pl1a_ef_47,
	pl1a_ef_48, pl1a_ef_49, pl1a_ef_50, pl1a_ef_51, pl1a_ef_52, pl1a_ef_53,
	pl1a_ef_54, pl1a_ef_55, pl1a_ef_56, pl1a_ef_57, pl1a_ef_58, pl1a_ef_59,
	pl1a_ef_60, pl1a_ef_61, pl1a_ef_62, pl1a_ef_63, 0,
};

const Sint32 *const pl1a_shot_tbl[] = {
	pl1a_shot_00, 0,
};

const Sint32 pl1a_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl1a_ef_02[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl1a_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl1a_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl1a_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl1a_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl1a_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl1a_ef_08[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl1a_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl1a_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     9,     -1 ),
};

const Sint32 pl1a_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    10,     -1 ),
};

const Sint32 pl1a_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl1a_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    12,     -1 ),
};

const Sint32 pl1a_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl1a_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    14,     -1 ),
};

const Sint32 pl1a_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    91,     -1 ),
};

const Sint32 pl1a_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    92,     -1 ),
};

const Sint32 pl1a_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    93,     -1 ),
};

const Sint32 pl1a_ef_20[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl1a_ef_21[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl1a_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl1a_ef_23[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl1a_ef_24[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl1a_ef_25[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl1a_ef_26[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   100,     -1 ),
};

const Sint32 pl1a_ef_27[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   101,     -1 ),
};

const Sint32 pl1a_ef_28[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   102,     -1 ),
};

const Sint32 pl1a_ef_29[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   103,     -1 ),
};

const Sint32 pl1a_ef_30[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   104,     -1 ),
};

const Sint32 pl1a_ef_31[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   105,     -1 ),
};

const Sint32 pl1a_ef_32[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    20,     -1 ),
};

const Sint32 pl1a_ef_33[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl1a_ef_34[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    45,     -1 ),
};

const Sint32 pl1a_ef_35[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    52,     -1 ),
};

const Sint32 pl1a_ef_36[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    58,     -1 ),
};

const Sint32 pl1a_ef_37[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    73,     -1 ),
};

const Sint32 pl1a_ef_37_loop[] = {
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    74,     -1 ),
	CG_NEXT( pl1a_ef_37_loop ),
};

const Sint32 pl1a_ef_38[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl1a_ef_39[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    83,     -1 ),
};

const Sint32 pl1a_ef_40[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    90,     -1 ),
};

const Sint32 pl1a_ef_54[] = {
	CG_EF_FRAME(    48,          0,    0,    0,   296,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   297,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(    32,          0,    0,    0,   299,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   300,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   301,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   302,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   307,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   308,     -1 ),
	CG_EF_FRAME(   -96,          0,    0,    0,   309,     -1 ),
};

const Sint32 pl1a_ef_55[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   310, 0x143c ),
	CG_EF_FRAME(     4,          0,    0,    1,   311,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   312,     -1 ),
};

const Sint32 pl1a_ef_61[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   627,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   628,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   629,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   630,     -1 ),
};

const Sint32 pl1a_ef_62[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   634,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   635,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   636,     -1 ),
};

const Sint32 pl1a_ef_63[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   631,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   632,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   633,     -1 ),
};

const Sint32 pl1a_ef_43[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   591,     -1 ),
};

const Sint32 pl1a_ef_44[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   592,     -1 ),
};

const Sint32 pl1a_ef_45[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   593,     -1 ),
};

const Sint32 pl1a_ef_46[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   594,     -1 ),
};

const Sint32 pl1a_ef_47[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   595,     -1 ),
};

const Sint32 pl1a_ef_48[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   697,     -1 ),
};

const Sint32 pl1a_ef_49[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   698,     -1 ),
};

const Sint32 pl1a_ef_50[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   699,     -1 ),
};

const Sint32 pl1a_ef_51[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   700,     -1 ),
};

const Sint32 pl1a_ef_52[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   701,     -1 ),
};

const Sint32 pl1a_ef_53[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   702,     -1 ),
};

const Sint32 pl1a_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl1a_ef_56[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   578,     -1 ),
};

const Sint32 pl1a_ef_57[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   579,     -1 ),
};

const Sint32 pl1a_ef_58[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   580,     -1 ),
};

const Sint32 pl1a_ef_59[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   581,     -1 ),
};

const Sint32 pl1a_ef_60[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   582,     -1 ),
};

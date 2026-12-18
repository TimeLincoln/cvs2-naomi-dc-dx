/* M. Bison (fighter 10): the animations, PL0A_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl0a_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl0a_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl0a.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl0a_GROUP_tbl     a group's animations
   pl0a_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl0a_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl0a_shot_NN, pl0a_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl0a_unused_NN     frames that nothing reaches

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

extern const Sint32 pl0a_nml_00[], pl0a_nml_01[], pl0a_nml_02[], pl0a_nml_03[], pl0a_nml_04[], pl0a_nml_05[],
	pl0a_nml_06[], pl0a_nml_06_loop[], pl0a_nml_07[], pl0a_nml_08[], pl0a_nml_09[], pl0a_nml_09_loop[],
	pl0a_nml_10[], pl0a_nml_11[], pl0a_nml_12[], pl0a_nml_12_loop[], pl0a_nml_13[], pl0a_nml_14[],
	pl0a_nml_15[], pl0a_nml_15_loop[], pl0a_nml_16[], pl0a_nml_16_loop[], pl0a_nml_17[], pl0a_nml_17_loop[],
	pl0a_unused_00[], pl0a_nml_18[], pl0a_nml_51[], pl0a_nml_21[], pl0a_nml_22[], pl0a_nml_23[],
	pl0a_nml_23_loop[], pl0a_nml_24[], pl0a_nml_25[], pl0a_nml_26[], pl0a_nml_26_loop[], pl0a_nml_27[],
	pl0a_nml_28[], pl0a_nml_29[], pl0a_nml_29_loop[], pl0a_nml_64[], pl0a_nml_65[], pl0a_nml_66[],
	pl0a_nml_62[], pl0a_nml_62_loop[], pl0a_nml_32[], pl0a_nml_34[], pl0a_nml_38[], pl0a_nml_37[],
	pl0a_nml_33[], pl0a_nml_35[], pl0a_nml_30[], pl0a_nml_30_loop[], pl0a_nml_36[], pl0a_nml_84[],
	pl0a_nml_81[], pl0a_nml_82[], pl0a_nml_44[], pl0a_nml_45[], pl0a_nml_83[], pl0a_nml_46[], pl0a_own_06[],
	pl0a_nml_42[], pl0a_unused_01[], pl0a_nml_39[], pl0a_nml_80[], pl0a_nml_80_loop[], pl0a_nml_40[],
	pl0a_dm_00[], pl0a_dm_01[], pl0a_dm_01_loop[], pl0a_dm_02[], pl0a_dm_02_loop[], pl0a_dm_03[],
	pl0a_dm_03_loop[], pl0a_dm_04[], pl0a_dm_04_loop[], pl0a_dm_05[], pl0a_dm_05_loop[], pl0a_dm_06[],
	pl0a_dm_06_loop[], pl0a_dm_07[], pl0a_dm_07_loop[], pl0a_dm_08[], pl0a_dm_08_loop[], pl0a_dm_09[],
	pl0a_dm_09_loop[], pl0a_dm_34[], pl0a_dm_19[], pl0a_dm_19_loop[], pl0a_dm_20[], pl0a_dm_21[], pl0a_dm_22[],
	pl0a_dm_27[], pl0a_dm_32[], pl0a_dm_33[], pl0a_dm_33_loop[], pl0a_nml_69[], pl0a_nml_70[], pl0a_nml_67[],
	pl0a_nml_68[], pl0a_nml_61[], pl0a_nml_52[], pl0a_dm_44[], pl0a_dm_35[], pl0a_dm_45[], pl0a_dm_23[],
	pl0a_dm_46[], pl0a_dm_36[], pl0a_dm_37[], pl0a_dm_39[], pl0a_dm_41[], pl0a_dm_42[], pl0a_dm_24[],
	pl0a_dm_26[], pl0a_dm_26_loop[], pl0a_dm_25[], pl0a_dm_25_loop[], pl0a_dm_47[], pl0a_dm_47_loop[],
	pl0a_dm_48[], pl0a_dm_48_loop[], pl0a_atck_00[], pl0a_atck_01[], pl0a_atck_02[], pl0a_atck_03[],
	pl0a_atck_04[], pl0a_atck_05[], pl0a_atck_06[], pl0a_atck_07[], pl0a_atck_08[], pl0a_atck_09[],
	pl0a_atck_10[], pl0a_atck_11[], pl0a_atck_12[], pl0a_atck_13[], pl0a_atck_14[], pl0a_atck_15[],
	pl0a_atck_16[], pl0a_atck_17[], pl0a_atck_18[], pl0a_atck_19[], pl0a_atck_20[], pl0a_atck_21[],
	pl0a_atck_22[], pl0a_atck_23[], pl0a_atck_24[], pl0a_atck_26[], pl0a_atck_30[], pl0a_atck_30_loop[],
	pl0a_atck_25[], pl0a_atck_27[], pl0a_atck_28[], pl0a_atck_29[], pl0a_nml_71[], pl0a_nml_72[],
	pl0a_nml_54[], pl0a_nml_56[], pl0a_nml_55[], pl0a_own_54[], pl0a_own_55[], pl0a_own_07[],
	pl0a_own_07_loop[], pl0a_own_08[], pl0a_own_08_loop[], pl0a_own_09[], pl0a_own_09_loop[], pl0a_own_10[],
	pl0a_own_61[], pl0a_own_61_loop[], pl0a_own_62[], pl0a_own_22[], pl0a_own_27[], pl0a_own_28[],
	pl0a_own_29[], pl0a_own_30[], pl0a_unused_02[], pl0a_own_31[], pl0a_own_32[], pl0a_own_65[], pl0a_own_24[],
	pl0a_own_24_loop[], pl0a_nml_58[], pl0a_own_21[], pl0a_own_21_loop[], pl0a_own_23[], pl0a_own_23_loop[],
	pl0a_own_00[], pl0a_own_01[], pl0a_own_02[], pl0a_own_03[], pl0a_own_11[], pl0a_own_12[], pl0a_own_13[],
	pl0a_own_14[], pl0a_own_15[], pl0a_own_16[], pl0a_own_17[], pl0a_own_18[], pl0a_own_19[], pl0a_own_20[],
	pl0a_own_35[], pl0a_own_35_loop[], pl0a_own_36[], pl0a_own_36_loop[], pl0a_own_37[], pl0a_own_37_loop[],
	pl0a_own_47[], pl0a_own_47_loop[], pl0a_own_48[], pl0a_own_49[], pl0a_own_50[], pl0a_own_51[],
	pl0a_own_51_loop[], pl0a_own_52[], pl0a_own_53[], pl0a_own_59[], pl0a_own_60[], pl0a_own_56[],
	pl0a_own_56_loop[], pl0a_own_57[], pl0a_own_58[], pl0a_own_38[], pl0a_own_38_loop[], pl0a_own_39[],
	pl0a_own_39_loop[], pl0a_own_40[], pl0a_own_40_loop[], pl0a_own_41[], pl0a_own_41_loop[], pl0a_own_42[],
	pl0a_own_42_loop[], pl0a_own_43[], pl0a_own_43_loop[], pl0a_own_44[], pl0a_own_44_loop[], pl0a_own_45[],
	pl0a_own_45_loop[], pl0a_own_46[], pl0a_own_46_loop[], pl0a_own_63[], pl0a_shot_00[], pl0a_ef_00[],
	pl0a_ef_01[], pl0a_ef_02[], pl0a_ef_03[], pl0a_ef_04[], pl0a_ef_57[], pl0a_ef_05[], pl0a_ef_06[],
	pl0a_ef_07[], pl0a_ef_08[], pl0a_ef_09[], pl0a_ef_10[], pl0a_ef_11[], pl0a_ef_12[], pl0a_ef_58[],
	pl0a_ef_13[], pl0a_ef_14[], pl0a_ef_15[], pl0a_ef_16[], pl0a_ef_17[], pl0a_ef_18[], pl0a_ef_19[],
	pl0a_ef_20[], pl0a_ef_21[], pl0a_ef_22[], pl0a_ef_23[], pl0a_ef_24[], pl0a_ef_25[], pl0a_ef_26[],
	pl0a_ef_27[], pl0a_ef_28[], pl0a_ef_29[], pl0a_ef_30[], pl0a_ef_31[], pl0a_ef_32[], pl0a_ef_33[],
	pl0a_ef_34[], pl0a_ef_35[], pl0a_ef_36[], pl0a_ef_37[], pl0a_ef_38[], pl0a_ef_39[], pl0a_ef_40[],
	pl0a_ef_59[], pl0a_ef_60[], pl0a_ef_61[], pl0a_ef_62[], pl0a_ef_63[], pl0a_ef_64[], pl0a_ef_65[],
	pl0a_ef_66[], pl0a_ef_67[], pl0a_ef_68[], pl0a_ef_69[], pl0a_ef_70[], pl0a_ef_71[], pl0a_ef_72[],
	pl0a_ef_73[], pl0a_ef_74[], pl0a_ef_75[], pl0a_ef_76[], pl0a_ef_77[], pl0a_ef_78[], pl0a_ef_79[],
	pl0a_ef_41[], pl0a_ef_42[], pl0a_ef_43[], pl0a_ef_44[], pl0a_ef_45[], pl0a_ef_46[], pl0a_ef_47[],
	pl0a_ef_48[], pl0a_ef_49[], pl0a_ef_50[], pl0a_ef_51[], pl0a_ef_52[], pl0a_ef_53[], pl0a_ef_54[],
	pl0a_ef_55[], pl0a_unused_03[], pl0a_ef_56[], pl0a_ef_80[], pl0a_ef_80_loop[], pl0a_ef_81[],
	pl0a_unused_04[];
extern const Sint32 *const pl0a_unk_04[], *const pl0a_nml_tbl[], *const pl0a_own_tbl[], *const pl0a_atck_tbl[],
	*const pl0a_dm_tbl[], *const pl0a_ef_tbl[], *const pl0a_shot_tbl[];
extern const Sint32 *const *const pl0a_grp_tbl[];
extern const void *const pl0a_char_head[];

const void *const pl0a_char_head[] = {
	pl0a_grp_tbl, pl0a_unk_04, pl0a_shot_tbl, pl0a_ef_tbl,
};

const Sint32 *const pl0a_unk_04[] = {
	pl0a_own_54, pl0a_own_55, pl0a_own_48, pl0a_own_49, pl0a_own_50, 0,
};

const Sint32 *const *const pl0a_grp_tbl[] = {
	pl0a_nml_tbl, pl0a_dm_tbl, pl0a_own_tbl, pl0a_atck_tbl, pl0a_nml_tbl, pl0a_dm_tbl,
	pl0a_own_tbl, pl0a_atck_tbl, pl0a_nml_tbl, pl0a_dm_tbl, pl0a_own_tbl, pl0a_atck_tbl,
};

const Sint32 *const pl0a_nml_tbl[] = {
	pl0a_nml_00, pl0a_nml_01, pl0a_nml_02, pl0a_nml_03, pl0a_nml_04, pl0a_nml_05,
	pl0a_nml_06, pl0a_nml_07, pl0a_nml_08, pl0a_nml_09, pl0a_nml_10, pl0a_nml_11,
	pl0a_nml_12, pl0a_nml_13, pl0a_nml_14, pl0a_nml_15, pl0a_nml_16, pl0a_nml_17,
	pl0a_nml_18, pl0a_nml_18, pl0a_nml_18, pl0a_nml_21, pl0a_nml_22, pl0a_nml_23,
	pl0a_nml_24, pl0a_nml_25, pl0a_nml_26, pl0a_nml_27, pl0a_nml_28, pl0a_nml_29,
	pl0a_nml_30, pl0a_nml_30, pl0a_nml_32, pl0a_nml_33, pl0a_nml_34, pl0a_nml_35,
	pl0a_nml_36, pl0a_nml_37, pl0a_nml_38, pl0a_nml_39, pl0a_nml_40, pl0a_nml_02,
	pl0a_nml_42, pl0a_nml_42, pl0a_nml_44, pl0a_nml_45, pl0a_nml_46, pl0a_nml_44,
	pl0a_nml_45, pl0a_nml_46, pl0a_nml_00, pl0a_nml_51, pl0a_nml_52, pl0a_nml_52,
	pl0a_nml_54, pl0a_nml_55, pl0a_nml_56, pl0a_nml_56, pl0a_nml_58, pl0a_nml_58,
	pl0a_nml_00, pl0a_nml_61, pl0a_nml_62, pl0a_nml_00, pl0a_nml_64, pl0a_nml_65,
	pl0a_nml_66, pl0a_nml_67, pl0a_nml_68, pl0a_nml_69, pl0a_nml_70, pl0a_nml_71,
	pl0a_nml_72, pl0a_nml_00, pl0a_nml_00, pl0a_nml_00, pl0a_nml_00, pl0a_nml_00,
	pl0a_nml_00, pl0a_nml_00, pl0a_nml_80, pl0a_nml_81, pl0a_nml_82, pl0a_nml_83,
	pl0a_nml_84, 0,
};

const Sint32 *const pl0a_own_tbl[] = {
	pl0a_own_00, pl0a_own_01, pl0a_own_02, pl0a_own_03, pl0a_own_03, pl0a_own_03,
	pl0a_own_06, pl0a_own_07, pl0a_own_08, pl0a_own_09, pl0a_own_10, pl0a_own_11,
	pl0a_own_12, pl0a_own_13, pl0a_own_14, pl0a_own_15, pl0a_own_16, pl0a_own_17,
	pl0a_own_18, pl0a_own_19, pl0a_own_20, pl0a_own_21, pl0a_own_22, pl0a_own_23,
	pl0a_own_24, pl0a_own_24, pl0a_own_24, pl0a_own_27, pl0a_own_28, pl0a_own_29,
	pl0a_own_30, pl0a_own_31, pl0a_own_32, pl0a_own_32, pl0a_own_32, pl0a_own_35,
	pl0a_own_36, pl0a_own_37, pl0a_own_38, pl0a_own_39, pl0a_own_40, pl0a_own_41,
	pl0a_own_42, pl0a_own_43, pl0a_own_44, pl0a_own_45, pl0a_own_46, pl0a_own_47,
	pl0a_own_48, pl0a_own_49, pl0a_own_50, pl0a_own_51, pl0a_own_52, pl0a_own_53,
	pl0a_own_54, pl0a_own_55, pl0a_own_56, pl0a_own_57, pl0a_own_58, pl0a_own_59,
	pl0a_own_60, pl0a_own_61, pl0a_own_62, pl0a_own_63, pl0a_own_18, pl0a_own_65,
	pl0a_own_65, 0,
};

const Sint32 *const pl0a_atck_tbl[] = {
	pl0a_atck_00, pl0a_atck_01, pl0a_atck_02, pl0a_atck_03, pl0a_atck_04, pl0a_atck_05,
	pl0a_atck_06, pl0a_atck_07, pl0a_atck_08, pl0a_atck_09, pl0a_atck_10, pl0a_atck_11,
	pl0a_atck_12, pl0a_atck_13, pl0a_atck_14, pl0a_atck_15, pl0a_atck_16, pl0a_atck_17,
	pl0a_atck_18, pl0a_atck_19, pl0a_atck_20, pl0a_atck_21, pl0a_atck_22, pl0a_atck_23,
	pl0a_atck_24, pl0a_atck_25, pl0a_atck_26, pl0a_atck_27, pl0a_atck_28, pl0a_atck_29,
	pl0a_atck_30, 0,
};

const Sint32 *const pl0a_dm_tbl[] = {
	pl0a_dm_00, pl0a_dm_01, pl0a_dm_02, pl0a_dm_03, pl0a_dm_04, pl0a_dm_05,
	pl0a_dm_06, pl0a_dm_07, pl0a_dm_08, pl0a_dm_09, pl0a_nml_21, pl0a_nml_22,
	pl0a_nml_23, pl0a_nml_24, pl0a_nml_25, pl0a_nml_26, pl0a_nml_27, pl0a_nml_28,
	pl0a_nml_29, pl0a_dm_19, pl0a_dm_20, pl0a_dm_21, pl0a_dm_22, pl0a_dm_23,
	pl0a_dm_24, pl0a_dm_25, pl0a_dm_26, pl0a_dm_27, pl0a_dm_19, pl0a_dm_21,
	pl0a_nml_30, pl0a_nml_30, pl0a_dm_32, pl0a_dm_33, pl0a_dm_34, pl0a_dm_35,
	pl0a_dm_36, pl0a_dm_37, pl0a_dm_37, pl0a_dm_39, pl0a_dm_39, pl0a_dm_41,
	pl0a_dm_42, pl0a_nml_52, pl0a_dm_44, pl0a_dm_45, pl0a_dm_46, pl0a_dm_47,
	pl0a_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl0a_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl0a_nml_00[] = {
	CG_FRAME(     9,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0a_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   117,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0a_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl0a_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0a_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   117,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0a_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   137,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   117,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0a_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0a_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   144,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   145,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   117,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0a_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_16_loop ),
};

/* nml 17: pl0a_sp0b7, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl0a_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_17_loop ),
};

const Sint32 pl0a_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x000007a0,
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0a_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl0a_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0a_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0a_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0a_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0a_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0a_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   154,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0a_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   154,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl0a_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   284,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0a_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   284,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   283,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   283,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_29_loop ),
};

const Sint32 pl0a_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   59,     0 ),
	CG_FRAME(    12,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   60,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   61,     0 ),
};

const Sint32 pl0a_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   281,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,   62,     0 ),
	CG_FRAME(    12,          0,    0,    0,   282,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,   63,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   281,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,   64,     0 ),
};

const Sint32 pl0a_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   283,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   284,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   283,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl0a_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   546,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   135,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   136,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0a_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl0a_nml_34[] = {
	CG_FRAME(     1,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 38: rate_run1 */
const Sint32 pl0a_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   158,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl0a_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   159,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   160, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   161,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   162,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   164,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0a_nml_33[] = {
	CG_FRAME(     3,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl0a_nml_35[] = {
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 30: pl_mv130, pl_escape_set; dm 31: pl_dm51 */
const Sint32 pl0a_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   186,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   195,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_30_loop ),
};

/* nml 36: ty00_app00 */
const Sint32 pl0a_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   220,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_36 ),
};

/* nml 84: ty00_app02 */
const Sint32 pl0a_nml_84[] = {
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0x1053,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   228,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   228,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: ty01_app00 */
const Sint32 pl0a_nml_81[] = {
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   247,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_81 ),
};

/* nml 82: ty01_app02 */
const Sint32 pl0a_nml_82[] = {
	CG_FRAME(     3,          0,    0,    0,   248, 0x102a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_44[] = {
	CG_FRAME(     6,          0,    9,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   26,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233, 0x3014,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_45[] = {
	CG_FRAME(     6,          0,    9,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   26,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 83: ty02_app00 */
const Sint32 pl0a_nml_83[] = {
	CG_FRAME(     8,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_83 ),
};

const Sint32 pl0a_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238, 0x3013,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    96,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl0a_sp020 */
const Sint32 pl0a_own_06[] = {
	CG_FRAME(     5,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0a_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_unused_01 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0a_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_80[] = {
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_80_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_80_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0a_nml_40[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

const Sint32 pl0a_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   514,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   515,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   516,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   517,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   518,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   520,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   554,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   555,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   556,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   534,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   535,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   536,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   537,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   540,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   541,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   542,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   526,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   528,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_00 ),
};

const Sint32 pl0a_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   513,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   513,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_01_loop ),
};

const Sint32 pl0a_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   514,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   513,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl0a_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   516,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   515,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   514,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   513,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_03_loop ),
};

const Sint32 pl0a_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   517,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   518,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   517,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_04_loop ),
};

const Sint32 pl0a_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   519,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   518,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   517,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0a_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   520,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   519,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   517,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_06_loop ),
};

const Sint32 pl0a_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_07_loop ),
};

const Sint32 pl0a_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   524,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_08_loop ),
};

const Sint32 pl0a_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   525,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   524,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_09_loop ),
};

const Sint32 pl0a_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   519,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl0a_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   533,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl0a_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   534,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl0a_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0a_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   537,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0a_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   539,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0a_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   540,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0a_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   543,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl0a_dm_27 ),
};

const Sint32 pl0a_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   521,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   519,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl0a_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   535,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl0a_dm_33_loop ),
};

/* nml 69: max_start_set */
const Sint32 pl0a_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl0a_nml_70[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl0a_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   178,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   178,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   178,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl0a_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   396,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   396,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   393,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl0a_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   285,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   287,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl0a_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   152,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl0a_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   205,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl0a_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   569,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   529,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   531,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   526,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   527,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   528,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   542,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl0a_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   532,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl0a_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   533,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl0a_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   534,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl0a_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   535,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl0a_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   536,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl0a_dm_42 ),
};

const Sint32 pl0a_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   533,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   134,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0a_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_26_loop[] = {
	CG_FRAME(    16,          0,    0,    0,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   551,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   553,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   551,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_26_loop ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0a_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0a_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   559,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   560,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   561, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   562,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   564,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   540, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   542,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   542,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0a_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   559,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   560,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   561, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   562,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   564,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   540, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   542,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   543,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_48_loop ),
};

const Sint32 pl0a_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   288, 0x3028,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   289, 0x1120,  73,    1,   4,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   289,     -1,  73,    1,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   290,     -1,  73,    0,   0,     0,   0,     0,   0,        0,     0,      0,   57,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   291,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   291,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   308, 0x3028,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   309, 0x1120,  39,    2,   4,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   309,     -1,  39,    2,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   310,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,   58,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   311,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   311,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   399, 0x3028,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400, 0x1221,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,   65,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  74,   93,   4,     0,   0,     0,   0,        0,     0,      0,   66,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  74,   93,   0,     0,   0,     0,   0,        0,     0,      0,   67,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   68,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   69,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   404,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   69,     0 ),
};

const Sint32 pl0a_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   405, 0x3028,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,   70,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406, 0x1221,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  75,   94,   4,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,  75,   94,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     6,          0,    0,    0,   409,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     5,          0,    0,    0,   410,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_04[] = {
	CG_FRAME(     1,          0,    0,    0,   312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313, 0x3028,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314, 0x1322,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  31,    4,   4,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316,     -1,  31,    4,   4,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     6,          0,    0,    0,   316,     -1,  31,    4,   0,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     8,          0,    0,    0,   317,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     7,          0,    0,    0,   318,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   292, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293, 0x1322,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,  28,    3,   0,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295,     -1,  29,   36,   4,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  29,   36,   4,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   296,     -1,  29,   36,   0,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_FRAME(     8,          0,    0,    0,   297,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     7,          0,    0,    0,   298,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300, 0x1123,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   301,     -1,  32,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   302,     -1,  32,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   303,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   330,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   323,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   139,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300, 0x1123,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   320,     -1,  33,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   321,     -1,  33,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   322,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   330,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   323,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   139,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_08[] = {
	CG_FRAME(     1,          0,    0,    0,   323,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x1224,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  35,   95,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  35,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   307,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1224,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  37,   96,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   328,     -1,  37,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_10[] = {
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x1325,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  35,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  35,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   307,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_11[] = {
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1325,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  78,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,  78,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   331, 0x3028,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   332, 0x1120,  76,    9,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   332,     -1,  76,    9,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   333,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   334,     -1,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   334,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_13[] = {
	CG_FRAME(     1,          3,    0,    0,   335,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   336,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337, 0x3028,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x1221,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  43,   97,   4,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  43,   97,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   343,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   335,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337, 0x3028,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x1322,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  43,   10,   4,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  43,   10,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(    10,          0,    0,    0,   341,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   343,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   343,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_15[] = {
	CG_FRAME(     1,          0,    0,    0,   344,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1123,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  45,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,  45,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   349,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413, 0x1224,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  45,   98,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  45,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   416,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   417,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   352, 0x1430,  46,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   353,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   354, 0x3028,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355, 0x1120,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,  47,   13,   4,     9,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(    20,          0,    0,    0,   357,     -1,  47,   13,   0,     8,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   354,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   354, 0x3028,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355, 0x1221,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,  47,   99,   4,     9,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(    10,          0,    0,    0,   357,     -1,  47,   99,   0,     8,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     5,          0,    0,    0,   355,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   354,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360, 0x3028,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361, 0x1322,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  47,   14,   4,    15,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  47,   14,   0,    16,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   364,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   365, 0x1123,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  48,   15,   4,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   367,     -1,  48,   15,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   365,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   3,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370, 0x1224,   3,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  49,  100,   4,    45,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   372,     -1,  49,  100,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  49,    0,   3,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   3,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   3,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   3,    0,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370, 0x1325,   3,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  49,   16,   4,    45,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   372,     -1,  49,   16,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   373,     -1,  49,    0,   3,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   3,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   3,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_24[] = {
	CG_FRAME(     1,          0,    0,    0,   374,     -1,   3,    0,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x3028,  50,    0,   0,    41,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x1120,  50,    0,   0,    39,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  50,   17,   4,    38,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(    20,          0,    0,    0,   378,     -1,  50,   17,   0,    39,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   374,     -1,   3,    0,   3,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   381,     -1,   3,    0,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x3028,  50,    0,   0,    41,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383, 0x1322,  50,    0,   0,    39,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  50,   80,   4,    38,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,  50,   80,   0,    39,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   3,    0,   3,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   3,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   360, 0x3028,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361, 0x1221,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  47,   18,   4,    15,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,  47,   18,   0,    16,   0,     0,   0,        0,     0,      0,   28,     0 ),
};

const Sint32 pl0a_atck_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   364,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_atck_30_loop ),
};

const Sint32 pl0a_atck_25[] = {
	CG_FRAME(     2,          0,    0,    1,   354, 0x3028,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   355, 0x1221,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    1,   356,     -1,  47,   19,   4,     9,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     6,          0,    0,    1,   357,     -1,  47,   19,   0,     8,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     5,          0,    0,    0,   358,     -1,  47,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   3,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1123,   3,    0,   0,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  77,   20,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   391,     -1,  77,   20,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   392,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_28[] = {
	CG_FRAME(     5,          0,    0,    0,   418, 0x1224,   3,    0,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419,     -1,  77,   92,   4,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   420,     -1,  77,   92,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   418,     -1,   3,    0,   3,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

const Sint32 pl0a_atck_29[] = {
	CG_FRAME(     3,          0,    0,    0,   393,     -1,   3,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x1325,   3,    0,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  51,   21,   4,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  51,   21,   0,    41,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   397,     -1,  51,    0,   3,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   3,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   3,    0,   3,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl0a_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   399, 0x3028,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400, 0x1221,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,   65,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  74,  105,   4,     0,   0,     0,   0,        0,     0,      0,   66,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  74,  105,   0,     0,   0,     0,   0,        0,     0,      0,   67,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   68,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   69,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   404,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,   69,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl0a_nml_72[] = {
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1325,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  37,  106,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,  37,  106,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0a_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0a_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl0a_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl0a_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   486,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   487, 0x300d,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   497, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    4,   498,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   500,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    8,   502,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   505,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   506, 0x1025,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   507, 0x300b,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   509,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   510,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   512,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   137,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,   139,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 7: pl0a_sp050 (7 + atck_level) */
const Sint32 pl0a_own_07[] = {
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   453, 0x302c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_07_loop[] = {
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   45,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   45,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   45,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   457,     -1,  66,   45,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   46,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   46,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   46,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   457,     -1,  66,   46,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_NEXT( pl0a_own_07_loop ),
};

const Sint32 pl0a_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   451,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   452, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   453, 0x302c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_08_loop[] = {
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   84,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   84,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   84,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   457,     -1,  66,   84,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   85,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   85,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   85,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   457,     -1,  66,   85,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_NEXT( pl0a_own_08_loop ),
};

const Sint32 pl0a_own_09[] = {
	CG_FRAME(     1,          0,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   451,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   452, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   453, 0x302c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_09_loop[] = {
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   71,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   71,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   71,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   457,     -1,  66,   71,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   454,     -1,  66,   72,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   455,     -1,  66,   72,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3,          0,    1,    0,   456,     -1,  66,   72,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   457,     -1,  66,   72,   0,     0,   0,     0,   0,        0,     0,      0,   56,     0 ),
	CG_NEXT( pl0a_own_09_loop ),
};

/* own 10: pl0a_sp052 */
const Sint32 pl0a_own_10[] = {
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 61: pl0a_sp0e0 */
const Sint32 pl0a_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   451, 0x3012,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   453, 0x302e,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_61_loop[] = {
	CG_FRAME(     1,          0,    1,    0,   454,     -1,  66,  103,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   455,     -1,  66,  103,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   456,     -1,  66,  104,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   457,     -1,  66,  104,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   454,     -1,  66,  103,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   455,     -1,  66,  103,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1,          0,    1,    0,   456,     -1,  66,  104,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    1,    0,   457,     -1,  66,  104,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_NEXT( pl0a_own_61_loop ),
};

/* own 62: pl0a_sp0e4 */
const Sint32 pl0a_own_62[] = {
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     4,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
};

/* own 22: ty02_app04, pl0a_sp071, pl0a_sp081 */
const Sint32 pl0a_own_22[] = {
	CG_FRAME(     6,          0,    0,    0,   134, 0x3019,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   3,    0,   2,     5,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   3,    0,   2,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   130,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl0a_sp082 (27 + atck_level) */
const Sint32 pl0a_own_27[] = {
	CG_FRAME(     1,          0,    0,    0,   130,     -1,  64,   37,   6,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   434, 0x301b,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_28[] = {
	CG_FRAME(     1,          0,    0,    0,   130,     -1,  64,   81,   6,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   434, 0x301b,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,   130,     -1,  64,   38,   6,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   434, 0x301b,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl0a_sp083 */
const Sint32 pl0a_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,   434, 0x301b,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   436,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438, 0x143d,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   438,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl0a_sp084 */
const Sint32 pl0a_own_31[] = {
	CG_FRAME(     4,          0,    0,    1,   544,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   545,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   546,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   547,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* own 32: pl0a_sp085 (32 + atck_level) */
const Sint32 pl0a_own_32[] = {
	CG_FRAME(     1,          0,    0,    0,   374, 0x3010,   3,    0,   2,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x3028,  50,    0,   2,    41,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x1022,  50,    0,   2,    39,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  50,   39,   4,    38,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(    16,          0,    0,    0,   378,     -1,  50,   39,   2,    39,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   380,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_65[] = {
	CG_FRAME(     4,          0,    0,    1,   438, 0x1025,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   544, 0x301a,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   545,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   546,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   3,    0,   2,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375, 0x3028,  50,    0,   2,    41,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376, 0x1022,  50,    0,   2,    39,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  50,   78,   4,    38,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(    16,          0,    0,    0,   378,     -1,  50,   78,   2,    39,   0,     0,   0,        0,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   380,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 24: pl0a_sp072 (24 + atck_level) */
const Sint32 pl0a_own_24[] = {
	CG_FRAME(     8,          0,    0,    1,   438, 0x1025,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   544, 0x301a,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   545,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   546,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446, 0x3028,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     3,          0,    0,    0,   447,     -1,   3,    0,   2,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     2,          0,    0,    0,   448,     -1,  65,   47,   4,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     8,          0,    0,    0,   448,     -1,  65,   47,   2,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_24_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_24_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl0a_nml_58[] = {
	CG_FRAME(    12,          0,    0,    2,   359,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   3,    0,   3,     9,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   360,     -1,   3,    0,   3,     9,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   3,    0,   3,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   130,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: ty02_app03, pl0a_sp070, pl0a_sp080 */
const Sint32 pl0a_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_21_loop ),
};

/* own 23: ty02_app05, pl0a_sp072, pl0a_sp073, pl0a_sp082, pl0a_sp083, pl0a_sp085, pl0a_sp086 */
const Sint32 pl0a_own_23[] = {
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_23_loop ),
};

const Sint32 pl0a_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   439, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_01[] = {
	CG_FRAME(     3,          0,    0,    0,   439, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_02[] = {
	CG_FRAME(     3,          0,    0,    0,   439, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl0a_sp002 (3 + atck_level) */
const Sint32 pl0a_own_03[] = {
	CG_FRAME(    10,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 11: pl0a_sp060 (11 + atck_level) */
const Sint32 pl0a_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   439, 0x301d,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   440, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   439, 0x301d,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   440, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   439, 0x301d,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   440, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 14: pl0a_sp064 (14 + atck_level) */
const Sint32 pl0a_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   439, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_15[] = {
	CG_FRAME(     4,          0,    0,    1,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   439, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_16[] = {
	CG_FRAME(     4,          0,    0,    1,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   439, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440, 0x143d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0x1025,  62,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443, 0x1025,  63,   61,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 17: pl0a_sp065 */
const Sint32 pl0a_own_17[] = {
	CG_FRAME(    20,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl0a_sp065 */
const Sint32 pl0a_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    2,   352, 0x1430,  46,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   138,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 19: pl0a_sp065 */
const Sint32 pl0a_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470, 0x143d,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   471, 0x3010,   3,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   474,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476, 0x1023,  67,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x1023,  68,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   479,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480, 0x1025,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   481, 0x3006,  69,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   482,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   483,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   484,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   485,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 20: pl0a_sp069 */
const Sint32 pl0a_own_20[] = {
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 35: pl0a_sp090 (35 + atck_level) */
const Sint32 pl0a_own_35[] = {
	CG_FRAME(     1,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     2,          0,    0,    0,   459, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     3,          0,    0,    1,   462, 0x3009,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     2,          0,    0,    1,   463,     -1,  53,   24,   4,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     3,          0,    0,    1,   464,     -1,  54,   25,   4,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,  54,   26,   0,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    1,   466,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   54,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   55,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_35_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_35_loop ),
};

const Sint32 pl0a_own_36[] = {
	CG_FRAME(     2,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     3,          0,    0,    1,   462, 0x3009,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     2,          0,    0,    1,   463,     -1,  53,   86,   4,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     2,          0,    0,    1,   464,     -1,  54,   87,   4,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   464,     -1,  54,   88,   4,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   465,     -1,  54,   89,   4,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     2,          0,    0,    1,   465,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    1,   466,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   54,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   55,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_36_loop ),
};

const Sint32 pl0a_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   46,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459, 0x302a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   47,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,   49,     0 ),
	CG_FRAME(     3,          0,    0,    1,   462, 0x3009,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,   50,     0 ),
	CG_FRAME(     2,          0,    0,    1,   463,     -1,  53,   66,   4,     0,   0,     0,   0,        0,     0,      0,   51,     0 ),
	CG_FRAME(     2,          0,    0,    1,   464,     -1,  54,   67,   4,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   464,     -1,  54,   68,   4,     0,   0,     0,   0,        0,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   465,     -1,  54,   69,   4,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     2,          0,    0,    1,   465,     -1,  54,   70,   0,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    1,   466,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   54,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,   55,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_37_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_37_loop ),
};

/* own 47: pl0a_sp0b0 */
const Sint32 pl0a_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   451, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x302b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   453,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_47_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   454,     -1,  60,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_47_loop ),
};

/* own 48: pl0a_sp0b4 (48 + atck_level) */
const Sint32 pl0a_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_NEXT( pl0a_own_48 ),
};

const Sint32 pl0a_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_NEXT( pl0a_own_49 ),
};

const Sint32 pl0a_own_50[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   455, 0x1023,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_NEXT( pl0a_own_50 ),
};

/* own 51: pl0a_sp0b5 */
const Sint32 pl0a_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490, 0x300a,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   137,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_51_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_51_loop ),
};

/* own 52: pl0a_sp0b4 */
const Sint32 pl0a_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl0a_sp0b4 */
const Sint32 pl0a_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl0a_sp030 */
const Sint32 pl0a_own_59[] = {
	CG_FRAME(     3,          0,    9,    0,   229,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    0,   230,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   26,    0,   231,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233, 0x3011,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   234, 0x302d,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 60: pl0a_sp032 */
const Sint32 pl0a_own_60[] = {
	CG_FRAME(     3,          0,    0,    0,   234, 0x302d,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -26,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -14,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   -9,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 56: pl0a_sp0c0 */
const Sint32 pl0a_own_56[] = {
	CG_FRAME(     6,          0,    0,    0,   421,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_56_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   422,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_56_loop ),
};

/* own 57: pl0a_sp0c1 */
const Sint32 pl0a_own_57[] = {
	CG_FRAME(     4,          0,    0,    1,   423, 0x300c,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   424, 0x1022,  56,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   425,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 58: pl0a_sp0c2 */
const Sint32 pl0a_own_58[] = {
	CG_FRAME(     6,          0,    0,    1,   427,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   428, 0x300d,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   429, 0x3029,  59,  102,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 38: pl0a_sp0a0 (38 + atck_level) */
const Sint32 pl0a_own_38[] = {
	CG_FRAME(     6,          0,    0,    0,   421,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_38_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   422,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_38_loop ),
};

const Sint32 pl0a_own_39[] = {
	CG_FRAME(     7,          0,    0,    0,   421,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_39_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   422,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_39_loop ),
};

const Sint32 pl0a_own_40[] = {
	CG_FRAME(     8,          0,    0,    0,   421,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_40_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   422,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_40_loop ),
};

/* own 41: pl0a_sp0a1 (41 + atck_level) */
const Sint32 pl0a_own_41[] = {
	CG_FRAME(     4,          0,    0,    1,   423, 0x300c,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   424, 0x1022,  56,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   425,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_41_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_41_loop ),
};

const Sint32 pl0a_own_42[] = {
	CG_FRAME(     4,          0,    0,    1,   423, 0x300c,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   424, 0x1022,  56,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   425,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_42_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_42_loop ),
};

const Sint32 pl0a_own_43[] = {
	CG_FRAME(     5,          0,    0,    1,   423, 0x300c,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   424, 0x1022,  56,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   425,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_43_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   426,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_43_loop ),
};

/* own 44: pl0a_sp0a2 (44 + atck_level) */
const Sint32 pl0a_own_44[] = {
	CG_FRAME(     6,          0,    0,    1,   427,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   428, 0x300d,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   429, 0x3029,  59,   28,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_44_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_44_loop ),
};

const Sint32 pl0a_own_45[] = {
	CG_FRAME(     6,          0,    0,    1,   427,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   428, 0x300d,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   429, 0x3029,  59,   91,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_45_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_45_loop ),
};

const Sint32 pl0a_own_46[] = {
	CG_FRAME(     6,          0,    0,    1,   427,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   428, 0x300d,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   429, 0x3029,  59,   30,   0,     0,   0,     0,   0,        0,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_46_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_46_loop ),
};

const Sint32 pl0a_own_63[] = {
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

const Sint32 *const pl0a_ef_tbl[] = {
	pl0a_ef_00, pl0a_ef_01, pl0a_ef_02, pl0a_ef_03, pl0a_ef_04, pl0a_ef_05,
	pl0a_ef_06, pl0a_ef_07, pl0a_ef_08, pl0a_ef_09, pl0a_ef_10, pl0a_ef_11,
	pl0a_ef_12, pl0a_ef_13, pl0a_ef_14, pl0a_ef_15, pl0a_ef_16, pl0a_ef_17,
	pl0a_ef_18, pl0a_ef_19, pl0a_ef_20, pl0a_ef_21, pl0a_ef_22, pl0a_ef_23,
	pl0a_ef_24, pl0a_ef_25, pl0a_ef_26, pl0a_ef_27, pl0a_ef_28, pl0a_ef_29,
	pl0a_ef_30, pl0a_ef_31, pl0a_ef_32, pl0a_ef_33, pl0a_ef_34, pl0a_ef_35,
	pl0a_ef_36, pl0a_ef_37, pl0a_ef_38, pl0a_ef_39, pl0a_ef_40, pl0a_ef_41,
	pl0a_ef_42, pl0a_ef_43, pl0a_ef_44, pl0a_ef_45, pl0a_ef_46, pl0a_ef_47,
	pl0a_ef_48, pl0a_ef_49, pl0a_ef_50, pl0a_ef_51, pl0a_ef_52, pl0a_ef_53,
	pl0a_ef_54, pl0a_ef_55, pl0a_ef_56, pl0a_ef_57, pl0a_ef_58, pl0a_ef_59,
	pl0a_ef_60, pl0a_ef_61, pl0a_ef_62, pl0a_ef_63, pl0a_ef_64, pl0a_ef_65,
	pl0a_ef_66, pl0a_ef_67, pl0a_ef_68, pl0a_ef_69, pl0a_ef_70, pl0a_ef_71,
	pl0a_ef_72, pl0a_ef_73, pl0a_ef_74, pl0a_ef_75, pl0a_ef_76, pl0a_ef_77,
	pl0a_ef_78, pl0a_ef_79, pl0a_ef_80, pl0a_ef_81, 0,
};

const Sint32 *const pl0a_shot_tbl[] = {
	pl0a_shot_00, 0,
};

const Sint32 pl0a_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   234,     -1 ),
};

const Sint32 pl0a_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   278,     -1 ),
};

const Sint32 pl0a_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    24,     -1 ),
};

const Sint32 pl0a_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl0a_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    26,     -1 ),
};

const Sint32 pl0a_ef_57[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    27,     -1 ),
};

const Sint32 pl0a_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    28,     -1 ),
};

const Sint32 pl0a_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    29,     -1 ),
};

const Sint32 pl0a_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    30,     -1 ),
};

const Sint32 pl0a_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    31,     -1 ),
};

const Sint32 pl0a_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl0a_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl0a_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    35,     -1 ),
};

const Sint32 pl0a_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl0a_ef_58[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl0a_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    38,     -1 ),
};

const Sint32 pl0a_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl0a_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    41,     -1 ),
};

const Sint32 pl0a_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    42,     -1 ),
};

const Sint32 pl0a_ef_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    43,     -1 ),
};

const Sint32 pl0a_ef_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    45,     -1 ),
};

const Sint32 pl0a_ef_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    46,     -1 ),
};

const Sint32 pl0a_ef_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    47,     -1 ),
};

const Sint32 pl0a_ef_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl0a_ef_22[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    49,     -1 ),
};

const Sint32 pl0a_ef_23[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    50,     -1 ),
};

const Sint32 pl0a_ef_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    51,     -1 ),
};

const Sint32 pl0a_ef_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    52,     -1 ),
};

const Sint32 pl0a_ef_26[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl0a_ef_27[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    55,     -1 ),
};

const Sint32 pl0a_ef_28[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    56,     -1 ),
};

const Sint32 pl0a_ef_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    57,     -1 ),
};

const Sint32 pl0a_ef_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    58,     -1 ),
};

const Sint32 pl0a_ef_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    59,     -1 ),
};

const Sint32 pl0a_ef_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    60,     -1 ),
};

const Sint32 pl0a_ef_33[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    81,     -1 ),
};

const Sint32 pl0a_ef_34[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    82,     -1 ),
};

const Sint32 pl0a_ef_35[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1 ),
};

const Sint32 pl0a_ef_36[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    40,     -1 ),
};

const Sint32 pl0a_ef_37[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    33,     -1 ),
};

const Sint32 pl0a_ef_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl0a_ef_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    53,     -1 ),
};

const Sint32 pl0a_ef_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    84,     -1 ),
};

const Sint32 pl0a_ef_59[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   107,     -1 ),
};

const Sint32 pl0a_ef_60[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl0a_ef_61[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   109,     -1 ),
};

const Sint32 pl0a_ef_62[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl0a_ef_63[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1 ),
};

const Sint32 pl0a_ef_64[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   112,     -1 ),
};

const Sint32 pl0a_ef_65[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    65,     -1 ),
};

const Sint32 pl0a_ef_66[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    66,     -1 ),
};

const Sint32 pl0a_ef_67[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    67,     -1 ),
};

const Sint32 pl0a_ef_68[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    68,     -1 ),
};

const Sint32 pl0a_ef_69[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl0a_ef_70[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl0a_ef_71[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl0a_ef_72[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl0a_ef_73[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1 ),
};

const Sint32 pl0a_ef_74[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl0a_ef_75[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1 ),
};

const Sint32 pl0a_ef_76[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    61,     -1 ),
};

const Sint32 pl0a_ef_77[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    62,     -1 ),
};

const Sint32 pl0a_ef_78[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    63,     -1 ),
};

const Sint32 pl0a_ef_79[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    64,     -1 ),
};

const Sint32 pl0a_ef_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl0a_ef_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    77,     -1 ),
};

const Sint32 pl0a_ef_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    78,     -1 ),
};

const Sint32 pl0a_ef_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    79,     -1 ),
};

const Sint32 pl0a_ef_45[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    80,     -1 ),
};

const Sint32 pl0a_ef_46[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    92,     -1 ),
};

const Sint32 pl0a_ef_47[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    93,     -1 ),
};

const Sint32 pl0a_ef_48[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl0a_ef_49[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl0a_ef_50[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl0a_ef_51[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl0a_ef_52[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl0a_ef_53[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl0a_ef_54[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   100,     -1 ),
};

const Sint32 pl0a_ef_55[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   101,     -1,   3,    0,   0,     0,  92,     0,  -1,      255,     3,      0,    0,     0 ),
};

const Sint32 pl0a_unused_03[] = {	/* nothing reaches it */
	0xffff005d,
	0x00000003,
	0xffff005e,
	0x00000003,
	0xffff005f,
	0x00000003,
	0xffff0060,
	0x00000003,
	0xffff0061,
	0x00000003,
	0xffff0062,
	0x00000003,
	0xffff0063,
	0x00004003,
	0xffff0064,
};

const Sint32 pl0a_ef_56[] = {
	CG_EF_FRAME(     2,          0,    0,    1,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     6,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    1,     7,     -1 ),
	CG_NEXT( pl0a_ef_56 ),
};

const Sint32 pl0a_ef_80[] = {
	CG_EF_FRAME(     1,          0,    0,    1,     8,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,     9,     -1 ),
};

const Sint32 pl0a_ef_80_loop[] = {
	CG_EF_FRAME(     1,          0,    0,    1,    10,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    11,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    12,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    13,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    14,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    15,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    16,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    1,    17,     -1 ),
	CG_NEXT( pl0a_ef_80_loop ),
};

const Sint32 pl0a_ef_81[] = {
	CG_EF_FRAME(     1,          0,    0,    1,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    21,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    22,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    23,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    1,    -1,     -1 ),
};

const Sint32 pl0a_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

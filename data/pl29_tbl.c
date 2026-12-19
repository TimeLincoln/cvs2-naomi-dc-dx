/* Rock Howard (fighter 41): the animations, PL29_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl29_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl29_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl29.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl29_GROUP_tbl     a group's animations
   pl29_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl29_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl29_shot_NN, pl29_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl29_unused_NN     frames that nothing reaches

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

extern const Sint32 pl29_nml_50[], pl29_nml_00[], pl29_nml_01[], pl29_nml_04[], pl29_nml_05[], pl29_nml_06[],
	pl29_nml_06_loop[], pl29_nml_07[], pl29_nml_08[], pl29_nml_09[], pl29_nml_09_loop[], pl29_nml_10[],
	pl29_nml_11[], pl29_nml_12[], pl29_nml_12_loop[], pl29_nml_13[], pl29_nml_14[], pl29_nml_15[],
	pl29_nml_15_loop[], pl29_nml_02[], pl29_nml_03[], pl29_nml_16[], pl29_nml_16_loop[], pl29_nml_17[],
	pl29_nml_17_loop[], pl29_nml_18[], pl29_nml_51[], pl29_nml_51_loop[], pl29_nml_19[], pl29_nml_19_loop[],
	pl29_nml_20[], pl29_nml_20_loop[], pl29_nml_37[], pl29_nml_38[], pl29_nml_21[], pl29_nml_22[],
	pl29_nml_23[], pl29_nml_24[], pl29_nml_25[], pl29_nml_26[], pl29_nml_27[], pl29_nml_28[], pl29_nml_29[],
	pl29_nml_30[], pl29_nml_30_loop[], pl29_nml_31[], pl29_nml_31_loop[], pl29_nml_32[], pl29_nml_34[],
	pl29_nml_54[], pl29_nml_55[], pl29_nml_56[], pl29_nml_57[], pl29_nml_33[], pl29_nml_35[], pl29_nml_36[],
	pl29_nml_81[], pl29_nml_81_loop[], pl29_nml_82[], pl29_nml_39[], pl29_nml_39_loop[], pl29_nml_40[],
	pl29_nml_44[], pl29_nml_44_loop[], pl29_nml_83[], pl29_nml_45[], pl29_nml_46[], pl29_nml_47[],
	pl29_nml_47_loop[], pl29_nml_84[], pl29_nml_84_loop[], pl29_nml_85[], pl29_nml_42[], pl29_nml_61[],
	pl29_nml_62[], pl29_nml_62_loop[], pl29_nml_64[], pl29_nml_65[], pl29_nml_66[], pl29_nml_67[],
	pl29_nml_68[], pl29_nml_69[], pl29_nml_70[], pl29_unused_00[], pl29_dm_00[], pl29_dm_01[],
	pl29_dm_01_loop[], pl29_dm_02[], pl29_dm_02_loop[], pl29_dm_03[], pl29_dm_03_loop[], pl29_dm_04[],
	pl29_dm_04_loop[], pl29_dm_05[], pl29_dm_05_loop[], pl29_dm_06[], pl29_dm_06_loop[], pl29_dm_07[],
	pl29_dm_07_loop[], pl29_dm_08[], pl29_dm_08_loop[], pl29_dm_09[], pl29_dm_09_loop[], pl29_dm_34[],
	pl29_dm_19[], pl29_dm_19_loop[], pl29_dm_20[], pl29_dm_20_loop[], pl29_dm_21[], pl29_dm_22[], pl29_dm_27[],
	pl29_dm_32[], pl29_dm_32_loop[], pl29_dm_33[], pl29_dm_33_loop[], pl29_nml_52[], pl29_dm_44[],
	pl29_dm_35[], pl29_dm_45[], pl29_dm_23[], pl29_dm_46[], pl29_dm_36[], pl29_dm_37[], pl29_dm_39[],
	pl29_dm_41[], pl29_dm_42[], pl29_dm_24[], pl29_dm_24_loop[], pl29_dm_26[], pl29_dm_25[], pl29_dm_25_loop[],
	pl29_dm_47[], pl29_dm_47_loop[], pl29_dm_48[], pl29_dm_48_loop[], pl29_own_01[], pl29_own_02[],
	pl29_own_02_loop[], pl29_own_03[], pl29_own_04[], pl29_own_05[], pl29_own_06[], pl29_own_06_loop[],
	pl29_own_07[], pl29_own_07_loop[], pl29_own_08[], pl29_own_08_loop[], pl29_own_09[], pl29_own_09_loop[],
	pl29_own_12[], pl29_own_15[], pl29_own_15_loop[], pl29_own_16[], pl29_own_16_loop[], pl29_own_17[],
	pl29_own_17_loop[], pl29_own_18[], pl29_own_21[], pl29_own_22[], pl29_own_25[], pl29_own_25_loop[],
	pl29_own_31[], pl29_own_26[], pl29_own_26_loop[], pl29_own_32[], pl29_own_27[], pl29_own_28[],
	pl29_own_29[], pl29_own_33[], pl29_unk_04_02[], pl29_own_34[], pl29_own_35[], pl29_own_36[],
	pl29_own_36_loop[], pl29_own_37[], pl29_own_38[], pl29_own_39[], pl29_own_40[], pl29_own_41[],
	pl29_own_42[], pl29_own_43[], pl29_own_44[], pl29_own_47[], pl29_own_50[], pl29_own_50_loop[],
	pl29_own_48[], pl29_own_51[], pl29_own_51_loop[], pl29_own_49[], pl29_own_49_loop[], pl29_own_52[],
	pl29_own_52_loop[], pl29_own_53[], pl29_own_56[], pl29_own_57[], pl29_own_58[], pl29_own_59[],
	pl29_own_62[], pl29_own_62_loop[], pl29_own_63[], pl29_own_63_loop[], pl29_own_64[], pl29_own_65[],
	pl29_own_65_loop[], pl29_own_66[], pl29_own_67[], pl29_own_68[], pl29_own_69[], pl29_own_70[],
	pl29_own_71[], pl29_own_72[], pl29_own_73[], pl29_own_74[], pl29_own_75[], pl29_own_76[], pl29_own_77[],
	pl29_own_77_loop[], pl29_own_00[], pl29_atck_00[], pl29_atck_01[], pl29_atck_02[], pl29_atck_03[],
	pl29_atck_04[], pl29_atck_05[], pl29_nml_71[], pl29_atck_06[], pl29_atck_07[], pl29_atck_08[],
	pl29_atck_09[], pl29_atck_10[], pl29_nml_72[], pl29_atck_11[], pl29_atck_12[], pl29_atck_13[],
	pl29_atck_14[], pl29_atck_15[], pl29_atck_16[], pl29_atck_17[], pl29_atck_18[], pl29_atck_19[],
	pl29_atck_20[], pl29_atck_21[], pl29_atck_22[], pl29_atck_23[], pl29_atck_30[], pl29_ef_00[], pl29_ef_01[],
	pl29_ef_02[], pl29_ef_23[], pl29_ef_03[], pl29_ef_05[], pl29_ef_06[], pl29_ef_07[], pl29_ef_08[],
	pl29_ef_09[], pl29_ef_10[], pl29_ef_11[], pl29_ef_12[], pl29_ef_13[], pl29_ef_14[], pl29_ef_15[],
	pl29_ef_16[], pl29_ef_17[], pl29_ef_18[], pl29_ef_19[], pl29_ef_20[], pl29_ef_20_loop[], pl29_ef_21[],
	pl29_ef_22[], pl29_ef_24[], pl29_ef_25[], pl29_ef_26[], pl29_ef_27[], pl29_ef_28[], pl29_ef_29[],
	pl29_ef_30[], pl29_ef_31[], pl29_ef_32[], pl29_ef_33[], pl29_ef_34[], pl29_shot_tbl[], pl29_shot_00[],
	pl29_shot_00_loop[], pl29_shot_01[], pl29_shot_01_loop[], pl29_shot_02[], pl29_shot_02_loop[],
	pl29_shot_03[], pl29_shot_04[], pl29_shot_05[], pl29_shot_06[], pl29_shot_07[], pl29_shot_08[],
	pl29_shot_09[], pl29_shot_10[], pl29_unused_01[];
extern const Sint32 *const pl29_unk_04[], *const pl29_nml_tbl[], *const pl29_own_tbl[], *const pl29_atck_tbl[],
	*const pl29_dm_tbl[], *const pl29_ef_tbl[];
extern const Sint32 *const *const pl29_grp_tbl[];
extern const void *const pl29_char_head[];

const void *const pl29_char_head[] = {
	pl29_grp_tbl, pl29_unk_04, pl29_shot_tbl, pl29_ef_tbl,
};

const Sint32 *const pl29_unk_04[] = {
	pl29_own_01, pl29_own_02, pl29_unk_04_02, pl29_own_33, pl29_own_34, 0,
};

const Sint32 *const *const pl29_grp_tbl[] = {
	pl29_nml_tbl, pl29_dm_tbl, pl29_own_tbl, pl29_atck_tbl, pl29_nml_tbl, pl29_dm_tbl,
	pl29_own_tbl, pl29_atck_tbl, pl29_nml_tbl, pl29_dm_tbl, pl29_own_tbl, pl29_atck_tbl,
};

const Sint32 *const pl29_nml_tbl[] = {
	pl29_nml_00, pl29_nml_01, pl29_nml_02, pl29_nml_03, pl29_nml_04, pl29_nml_05,
	pl29_nml_06, pl29_nml_07, pl29_nml_08, pl29_nml_09, pl29_nml_10, pl29_nml_11,
	pl29_nml_12, pl29_nml_13, pl29_nml_14, pl29_nml_15, pl29_nml_16, pl29_nml_17,
	pl29_nml_18, pl29_nml_19, pl29_nml_20, pl29_nml_21, pl29_nml_22, pl29_nml_23,
	pl29_nml_24, pl29_nml_25, pl29_nml_26, pl29_nml_27, pl29_nml_28, pl29_nml_29,
	pl29_nml_30, pl29_nml_31, pl29_nml_32, pl29_nml_33, pl29_nml_34, pl29_nml_35,
	pl29_nml_36, pl29_nml_37, pl29_nml_38, pl29_nml_39, pl29_nml_40, pl29_nml_02,
	pl29_nml_42, pl29_nml_42, pl29_nml_44, pl29_nml_45, pl29_nml_46, pl29_nml_47,
	pl29_nml_45, pl29_nml_45, pl29_nml_50, pl29_nml_51, pl29_nml_52, pl29_nml_52,
	pl29_nml_54, pl29_nml_55, pl29_nml_56, pl29_nml_57, pl29_nml_50, pl29_nml_50,
	pl29_nml_00, pl29_nml_61, pl29_nml_62, pl29_nml_00, pl29_nml_64, pl29_nml_65,
	pl29_nml_66, pl29_nml_67, pl29_nml_68, pl29_nml_69, pl29_nml_70, pl29_nml_71,
	pl29_nml_72, pl29_nml_00, pl29_nml_00, pl29_nml_00, pl29_nml_00, pl29_nml_00,
	pl29_nml_00, pl29_nml_00, pl29_nml_36, pl29_nml_81, pl29_nml_82, pl29_nml_83,
	pl29_nml_84, pl29_nml_85, 0,
};

const Sint32 *const pl29_own_tbl[] = {
	pl29_own_00, pl29_own_01, pl29_own_02, pl29_own_03, pl29_own_04, pl29_own_05,
	pl29_own_06, pl29_own_07, pl29_own_08, pl29_own_09, pl29_own_09, pl29_own_09,
	pl29_own_12, pl29_own_12, pl29_own_12, pl29_own_15, pl29_own_16, pl29_own_17,
	pl29_own_18, pl29_own_18, pl29_own_18, pl29_own_21, pl29_own_22, pl29_own_22,
	pl29_own_22, pl29_own_25, pl29_own_26, pl29_own_27, pl29_own_28, pl29_own_29,
	pl29_own_28, pl29_own_31, pl29_own_32, pl29_own_33, pl29_own_34, pl29_own_35,
	pl29_own_36, pl29_own_37, pl29_own_38, pl29_own_39, pl29_own_40, pl29_own_41,
	pl29_own_42, pl29_own_43, pl29_own_44, pl29_own_44, pl29_own_44, pl29_own_47,
	pl29_own_48, pl29_own_49, pl29_own_50, pl29_own_51, pl29_own_52, pl29_own_53,
	pl29_own_53, pl29_own_53, pl29_own_56, pl29_own_57, pl29_own_58, pl29_own_59,
	pl29_own_59, pl29_own_59, pl29_own_62, pl29_own_63, pl29_own_64, pl29_own_65,
	pl29_own_66, pl29_own_67, pl29_own_68, pl29_own_69, pl29_own_70, pl29_own_71,
	pl29_own_72, pl29_own_73, pl29_own_74, pl29_own_75, pl29_own_76, pl29_own_77,
	pl29_own_18, 0,
};

const Sint32 *const pl29_atck_tbl[] = {
	pl29_atck_00, pl29_atck_01, pl29_atck_02, pl29_atck_03, pl29_atck_04, pl29_atck_05,
	pl29_atck_06, pl29_atck_07, pl29_atck_08, pl29_atck_09, pl29_atck_10, pl29_atck_11,
	pl29_atck_12, pl29_atck_13, pl29_atck_14, pl29_atck_15, pl29_atck_16, pl29_atck_17,
	pl29_atck_18, pl29_atck_19, pl29_atck_20, pl29_atck_21, pl29_atck_22, pl29_atck_23,
	pl29_atck_18, pl29_atck_19, pl29_atck_20, pl29_atck_21, pl29_atck_22, pl29_atck_23,
	pl29_atck_30, pl29_nml_00, 0,
};

const Sint32 *const pl29_dm_tbl[] = {
	pl29_dm_00, pl29_dm_01, pl29_dm_02, pl29_dm_03, pl29_dm_04, pl29_dm_05,
	pl29_dm_06, pl29_dm_07, pl29_dm_08, pl29_dm_09, pl29_nml_21, pl29_nml_22,
	pl29_nml_23, pl29_nml_24, pl29_nml_25, pl29_nml_26, pl29_nml_27, pl29_nml_28,
	pl29_nml_29, pl29_dm_19, pl29_dm_20, pl29_dm_21, pl29_dm_22, pl29_dm_23,
	pl29_dm_24, pl29_dm_25, pl29_dm_26, pl29_dm_27, pl29_dm_19, pl29_dm_21,
	pl29_nml_30, pl29_nml_31, pl29_dm_32, pl29_dm_33, pl29_dm_34, pl29_dm_35,
	pl29_dm_36, pl29_dm_37, pl29_dm_37, pl29_dm_39, pl29_dm_39, pl29_dm_41,
	pl29_dm_42, pl29_nml_52, pl29_dm_44, pl29_dm_45, pl29_dm_46, pl29_dm_47,
	pl29_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl29_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,       88,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 0: pl29_win0, pl29_appear2, vs16_appear3, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl29_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl29_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl29_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   397,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl29_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   396,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   396,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl29_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   400,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl29_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   402,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   403,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   404,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   404,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl29_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl29_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl29_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl29_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   397,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl29_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,   385,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl29_nml_51[] = {
	CG_FRAME(     5,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_51_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_51_loop ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl29_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,   385,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_19_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl29_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,   385,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_20_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl29_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   419,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   420, 0x1436, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424, 0x1437, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   425,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   426,     -1, 114,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl29_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   913,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   914,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl29_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl29_nml_22[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl29_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl29_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl29_nml_25[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   413,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl29_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   413,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 27: pl_guard_set */
const Sint32 pl29_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   571,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_28[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   572,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl29_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   572,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   571,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl29_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   395,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   443,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   444,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   445,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   447,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   448,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   449,     -1, 147,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl29_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   350,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_31_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl29_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl29_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl29_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl29_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21 */
const Sint32 pl29_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 57: pl_move21 */
const Sint32 pl29_nml_57[] = {
	CG_FRAME(     3,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl29_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl29_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 36: pl29_appear0 */
const Sint32 pl29_nml_36[] = {
	CG_FRAME(    12,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475, 0x302e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484, 0x302e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   487,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   489,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 81: vs16_appear0 */
const Sint32 pl29_nml_81[] = {
	CG_FRAME(    16,          0,    0,    0,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   553,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   554,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_81_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_81_loop ),
};

/* nml 82: vs16_appear2 */
const Sint32 pl29_nml_82[] = {
	CG_FRAME(     6,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   559, 0x1021,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(   100,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl29_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl29_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461, 0xf005,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_44_loop ),
};

/* nml 83: pl29_win_type0 */
const Sint32 pl29_nml_83[] = {
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   350, 0xf007,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   504, 0xf008,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   505, 0x302f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   516,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
};

const Sint32 pl29_nml_46[] = {
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   518, 0xf006,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519, 0x1053,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   525,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   526,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   948,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   541, 0xf009,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_47_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   542,     -1,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   543,     -1,   1,    0,   3,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_47_loop ),
};

/* nml 84: pl29_win_type3 */
const Sint32 pl29_nml_84[] = {
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   545, 0xf00a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_84_loop[] = {
	CG_FRAME(    12,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   551,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   550,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_84_loop ),
};

const Sint32 pl29_nml_85[] = {
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl29_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    15,  FRAME_END,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl29_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   460,     -1, 148,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   573,     -1, 148,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   574,     -1, 148,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl29_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_62_loop ),
};

const Sint32 pl29_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   566,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   567,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,          0,    0,    0,   568,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   570,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl29_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   436,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   437,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   438,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    1,   439,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   439,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl29_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   679,     -1,  11,    0,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   679,     -1,  11,    0,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   679,     -1,  11,    0,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl29_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl29_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_unused_00[] = {	/* nothing reaches it */
	0x00000004,
	0xffff015e,
	0x00030001,
	0x00000000,
	0x00000000,
};

const Sint32 pl29_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   944,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   945,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   946,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   947,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   948,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   949,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   950,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   951,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   952,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   979,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   980,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   981,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   982,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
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
	CG_FRAME(     8,          0,    0,   26,   959,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   957,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   957,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   957,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_00 ),
};

const Sint32 pl29_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   944,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   945,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl29_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   944,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_01_loop ),
};

const Sint32 pl29_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   945,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   946,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   945,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl29_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   944,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl29_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   946,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   947,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   946,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   945,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl29_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   944,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_03_loop ),
};

const Sint32 pl29_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   948,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   949,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl29_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   948,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl29_dm_04_loop ),
};

const Sint32 pl29_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   949,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   950,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   949,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl29_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   948,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl29_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl29_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   950,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   951,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   950,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   949,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl29_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   948,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl29_dm_06_loop ),
};

const Sint32 pl29_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   953,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   954,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl29_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   953,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl29_dm_07_loop ),
};

const Sint32 pl29_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   955,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   954,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl29_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   953,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl29_dm_08_loop ),
};

const Sint32 pl29_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   955,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   956,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   955,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl29_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   953,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl29_dm_09_loop ),
};

const Sint32 pl29_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   950,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl29_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   962,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl29_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl29_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl29_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   966,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl29_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   966,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl29_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl29_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   967,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   967,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl29_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   968,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   969,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   970,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl29_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   971,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl29_dm_27 ),
};

const Sint32 pl29_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   952,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   952,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_32_loop ),
};

const Sint32 pl29_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   950,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   979,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   980,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   981,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   982,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   979,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   980,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   981,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   982,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl29_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   964,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl29_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl29_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   455,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl29_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   457,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   459,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl29_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   572,     -1,   3,    0,   5,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   991,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   992,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   958,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   959,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   960,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

const Sint32 pl29_dm_46[] = {
	CG_FRAME(     4,          0,    0,    0,   957,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   968,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   969,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   970,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   971,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl29_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   961,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl29_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   962,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl29_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   963,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl29_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   964,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl29_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   965,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl29_dm_42 ),
};

const Sint32 pl29_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   962,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   972,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   973,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   974,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   394,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl29_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   975,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   976,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   977,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   978,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   977,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   976,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl29_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   350,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl29_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   944,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   983,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   984,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   985, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   986,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   987,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   988,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   989,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   990,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   968, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   970,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   350,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl29_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   944,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   983,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   984,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   985, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   986,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   987,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   988,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   989,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   990,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   968, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   970,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_dm_48_loop ),
};

/* own 1: pl29_nage0 */
const Sint32 pl29_own_01[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   931,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   932,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   933, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   934,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   935,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   936, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   937,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     6 ),
	CG_FRAME(     6,          0,    0,    1,   937,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     6 ),
	CG_FRAME(     7,          0,    0,    0,   938,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   939,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   940,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl29_nage0 */
const Sint32 pl29_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   941,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   942,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   943, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   702, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   705,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   706,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   707,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

const Sint32 pl29_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_02_loop ),
};

/* own 3: pl29_sp00 (3 + atck_level) */
const Sint32 pl29_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   722,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   723, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   724, 0x3029,  90,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    1,   727,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   728,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     7,          0,    0,    0,   729,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   730,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   731,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    4,   732,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   733,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_own_04[] = {
	CG_FRAME(     3,          0,    0,    0,   722,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   723, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   724, 0x3029,  90,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    1,   727,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   728,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     7,          0,    0,    0,   729,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   730,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   731,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    4,   732,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   733,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   722,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   723, 0x3019,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   724, 0x3029,  90,    0,   1,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     3,          0,    0,    0,   725,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  91,    0,   1,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     3,          0,    0,    2,   727,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     5,          0,    0,    0,   734,     -1,  92,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,  94,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,  95,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     3,          0,    0,    0,   737,     -1,  96,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    0,    1,   738, 0x3029,  96,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   739,     -1,  96,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    0,    0,   740,     -1,  96,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   741,     -1,  96,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    4,   742,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   743,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    0,   744,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    8,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    0,   744,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    8,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 6: pl29_sp10 (6 + atck_level) */
const Sint32 pl29_own_06[] = {
	CG_FRAME(     3,          0,    8,    1,   753, 0x301a,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    1,   754, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   755,     -1, 149,   33,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   756, 0x143c, 102,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   757,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_06_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   759, 0x1022,  99,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   760,     -1,  99,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   761,     -1,  99,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   762, 0x1022,  99,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   763,     -1,  99,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   764,     -1,  99,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_06_loop ),
};

const Sint32 pl29_own_07[] = {
	CG_FRAME(     3,          0,    8,    1,   753, 0x301a,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    1,   754, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   755,     -1, 150,   36,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   756, 0x143c, 102,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   757,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_07_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   759, 0x1022,  99,   37,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   760,     -1,  99,   38,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   761,     -1,  99,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   762, 0x1022,  99,   38,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   763,     -1,  99,   37,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   764,     -1,  99,   38,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_07_loop ),
};

const Sint32 pl29_own_08[] = {
	CG_FRAME(     3,          0,    8,    1,   753, 0x301a,  10,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    1,   754, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   755,     -1,   9,   39,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   756, 0x143c, 102,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   757,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   758,     -1, 103,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_08_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   759, 0x1022,  99,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   760,     -1,  99,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   761,     -1,  99,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   762, 0x1022,  99,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   763,     -1,  99,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   764,     -1,  99,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_08_loop ),
};

/* own 9: pl29_sp12 (9 + atck_level) */
const Sint32 pl29_own_09[] = {
	CG_FRAME(     3,          0,    0,    0,   757,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   765,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_09_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_09_loop ),
};

/* own 12: pl29_sp13 (12 + atck_level) */
const Sint32 pl29_own_12[] = {
	CG_FRAME(    10,          0,    0,    0,   397, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    8,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 15: pl29_sp20 (15 + atck_level) */
const Sint32 pl29_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   769,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   770, 0x301b, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   771, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   772,     -1, 107,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   773,     -1, 107,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   773,     -1, 107,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_15_loop ),
};

const Sint32 pl29_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   769,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   770, 0x301b, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   771, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_16_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   772,     -1, 107,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   773,     -1, 107,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   773,     -1, 107,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_16_loop ),
};

const Sint32 pl29_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   769,     -1, 104,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   770, 0x301b, 105,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   771, 0x1022, 106,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_17_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   772,     -1, 107,   44,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   773,     -1, 107,   44,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   773,     -1, 107,   44,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_NEXT( pl29_own_17_loop ),
};

/* own 18: pl29_sp22 (18 + atck_level); own 78: pl29_spb2 */
const Sint32 pl29_own_18[] = {
	CG_FRAME(     2,          0,    0,    4,   774,     -1, 107,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   775,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    3,   776,     -1, 109,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   776,     -1, 109,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   770, 0x1440, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1, 105,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   778,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 21: pl29_sp22 */
const Sint32 pl29_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   774,     -1, 107,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   781, 0x301c, 110,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   781,     -1, 110,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   782, 0x1022, 111,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   783, 0x3028, 112,   45,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   784,     -1, 112,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   785,     -1, 112,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   786,     -1, 112,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(    12,          0,    0,    0,   787,     -1, 112,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   788,     -1, 113,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 22: pl29_sp30 (22 + atck_level) */
const Sint32 pl29_own_22[] = {
	CG_FRAME(     5,          0,    0,    0,   419,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   420, 0x1436, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424, 0x1437, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   425,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   426,     -1, 114,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_22 ),
};

/* own 25: pl29_sp31 (25 + atck_level) */
const Sint32 pl29_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   789,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   790,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   791,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   792, 0x301d, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   793, 0x1022, 116,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793, 0x3028, 116,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   794,     -1, 117,   46,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   795,     -1, 117,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   796,     -1, 117,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   796,     -1, 117,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_25_loop ),
};

/* own 31: pl29_sp33 (31 + atck_level) */
const Sint32 pl29_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   797,     -1, 121,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   798,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   799,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   800,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   789,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   790,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   791,     -1, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   792, 0x301d, 115,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   793, 0x1022, 116,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793, 0x3028, 116,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   794,     -1, 117,   47,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   795,     -1, 117,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   796,     -1, 117,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_26_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   796,     -1, 117,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_26_loop ),
};

const Sint32 pl29_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   797,     -1, 121,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   798,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   799,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   800,     -1, 100,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 27: pl29_sp31 */
const Sint32 pl29_own_27[] = {
	CG_FRAME(     4,          0,    0,    1,   801,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   802,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   803,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   804,     -1, 118,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    8,    4,   805,     -1, 118,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    4,   806,     -1, 118,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   807,     -1, 119,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   808,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 28: pl29_sp31 (28 + atck_level) */
const Sint32 pl29_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,   774, 0x144b, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   775,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   776,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   777,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   778,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_own_29[] = {
	CG_FRAME(     3,          0,    0,    0,   774, 0x144b, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   775,     -1, 108,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   776,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   777,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1, 120,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   780,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 33: pl29_sp40 */
const Sint32 pl29_own_33[] = {
#ifdef CVS2_REV2
	CG_FRAME(     3,          0,    0,    0,   810,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   811,     -1, 122,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   812,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     3,          0,    0,    0,   810,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   811,     -1, 122,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   812,     -1, 123,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl29_unk_04_02[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    1,   813,     -1, 123,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   814,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   815, 0x301e,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   816,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   817,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   818,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   819,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   820,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   821,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   822,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   823,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   824,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    7,   825,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   930,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   744,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    1,   813,     -1, 123,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   814,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   815, 0x301e,   1,    0,   0,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   816,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   817,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   818,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   819,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   820,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   821,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   822,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   823,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   824,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    7,   825,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   930,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   744,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 34: pl29_sp42 */
const Sint32 pl29_own_34[] = {
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,   817,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   818,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   819,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   820,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   821,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   822,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    7,   823,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   835,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     2,          0,    0,    0,   817,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   818,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   819,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   820,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   821,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   822,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    7,   823,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   835,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 35: pl29_sp41 */
const Sint32 pl29_own_35[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    0,   836,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   837, 0x300e, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   838,     -1, 123,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   839,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   840,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    0,   836,     -1, 123,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   837, 0x300e, 123,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   838,     -1, 123,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   839,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   840,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 36: pl29_sp43 */
const Sint32 pl29_own_36[] = {
	CG_FRAME(     4,          0,    0,    7,   841, 0x300f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   842,     -1, 124,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   843,     -1, 124,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_36_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   844,     -1, 124,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   845,     -1, 124,    0,   0,     0,   2,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_36_loop ),
};

/* own 37: pl29_sp44 */
const Sint32 pl29_own_37[] = {
	CG_FRAME(     1,          0,    0,    0,   846, 0x301f, 124,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   846, 0x302b, 124,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   847,     -1, 125,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   848,     -1, 126,   49,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   849,     -1, 126,   49,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   850,     -1, 126,   49,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   851,     -1, 126,    0,   3,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   852,     -1, 126,    0,   3,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   853,     -1, 125,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   854,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   855,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 38: pl29_sp50 (38 + atck_level) */
const Sint32 pl29_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   875,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   876,     -1,   1,    0,   0,     0,   0,    14,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   877, 0x3008, 127,    0,   0,     0,   0,    14,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   878,     -1, 127,    0,   0,     0,   0,    14,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   878,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   879,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   880,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   880,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   856,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   857,     -1,   1,    0,   0,     0,   0,    15,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   858, 0x3008, 127,    0,   0,     0,   0,    15,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   859,     -1, 127,    0,   0,     0,   0,    15,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   859,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   868,     -1, 127,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   869,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   869,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   870,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   871,     -1,   2,    0,   0,     0,   0,    16,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   872, 0x3008,   2,    0,   0,     0,   0,    16,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   873,     -1,   2,    0,   0,     0,   0,    16,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   873,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   874,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   870,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   870,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl29_crack_set (41 + atck_level) */
const Sint32 pl29_own_41[] = {
	CG_FRAME(     1,          0,    0,    0,   878,     -1, 127,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   443,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1, 128,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   861,     -1, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   862, 0x3020, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   863, 0x1025, 130,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   864,     -1, 131,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   865,     -1, 132,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_42[] = {
	CG_FRAME(     1,          0,    0,    0,   859,     -1, 127,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   443,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1, 128,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   861,     -1, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   862, 0x3020, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   863, 0x1025, 130,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   864,     -1, 131,   86,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   865,     -1, 132,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_43[] = {
	CG_FRAME(     1,          0,    0,    0,   873,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   860,     -1, 128,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   861,     -1, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   862,     -1, 129,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   863, 0x3020, 130,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   864, 0x1025, 131,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   865,     -1, 132,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 44: pl29_sp53 (44 + atck_level) */
const Sint32 pl29_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,   866,     -1, 133,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   867,     -1, 134,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   798, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   799,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   800,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

/* own 47: pl29_sp60 (47 + atck_level) */
const Sint32 pl29_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   897,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   898,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    1,   886, 0x3022,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 50: pl29_sp63 (50 + atck_level) */
const Sint32 pl29_own_50[] = {
	CG_FRAME(     2,          0,    0,    0,   887,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   888,     -1, 135,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   889,     -1, 136,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   890, 0x302c, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_50_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   891,     -1, 137,   78,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   892,     -1, 137,   78,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   893,     -1, 137,   78,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   892,     -1, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_50_loop ),
};

const Sint32 pl29_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   897,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   898,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    1,   886, 0x3022,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_51[] = {
	CG_FRAME(     2,          0,    0,    0,   887,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   888,     -1, 135,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   889,     -1, 136,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   890, 0x302c, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_51_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   891,     -1, 137,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   892,     -1, 137,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   893,     -1, 137,   79,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   892,     -1, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_51_loop ),
};

const Sint32 pl29_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   881,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   882,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   883, 0x3023,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_49_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   884,     -1,   1,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   883,     -1,   1,    0,   0,     0,   3,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_49_loop ),
};

const Sint32 pl29_own_52[] = {
	CG_FRAME(     1,          0,    0,    0,   885,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   886,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   887,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   888,     -1, 135,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   889,     -1, 136,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    1,   890, 0x3024, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   890, 0x302c, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
};

const Sint32 pl29_own_52_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   891,     -1, 137,   80,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     3,          0,    0,    0,   892,     -1, 137,   80,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     3,          0,    0,    0,   893,     -1, 137,   80,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   892,     -1, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_NEXT( pl29_own_52_loop ),
};

/* own 53: pl29_sp65 (53 + atck_level) */
const Sint32 pl29_own_53[] = {
#ifdef CVS2_REV2
	CG_FRAME(    12,          0,    0,    0,   894,     -1, 137,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   895,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   896,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    12,          0,    0,    0,   894,     -1, 137,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   895,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   896,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   766,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 56: pl29_sp70 (56 + atck_level) */
const Sint32 pl29_own_56[] = {
	CG_FRAME(     2,          0,    0,    0,   899,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   900,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   901, 0x3021,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   902,     -1, 138,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   903,     -1, 139,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   904, 0x1022, 140,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   905, 0x302d, 141,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907,     -1, 141,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1, 141,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907, 0x1022, 141,   52,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   908,     -1, 141,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1, 141,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   909,     -1, 141,   55,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   899,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   900,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   901, 0x3021,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   902,     -1, 138,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   903,     -1, 139,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   904, 0x1022, 140,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   905, 0x302d, 141,   81,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   81,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907,     -1, 141,   81,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1, 141,   81,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907,     -1, 141,   81,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   908,     -1, 141,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1, 141,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1, 141,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1, 141,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   909,     -1, 141,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_58[] = {
	CG_FRAME(     2,          0,    0,    0,   899,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   900,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   901, 0x3021,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   902,     -1, 138,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   903,     -1, 139,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   904, 0x1022, 140,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   905, 0x302d, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907,     -1, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   907,     -1, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1, 141,   54,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   908,     -1, 141,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1, 141,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   909,     -1, 141,   54,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl29_sp74 (59 + atck_level) */
const Sint32 pl29_own_59[] = {
#ifdef CVS2_REV2
	CG_FRAME(     3,          0,    0,    0,   910,     -1, 142,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   911,     -1, 142,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   912,     -1, 142,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   913,     -1, 142,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   914,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     3,          0,    0,    0,   910,     -1, 142,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   911,     -1, 142,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   912,     -1, 142,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   913,     -1, 142,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   914,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 62: pl29_sp74 */
const Sint32 pl29_own_62[] = {
	CG_FRAME(     5,          0,    0,    0,   635,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   637, 0x1022,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637, 0x3026,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   638,     -1,  64,   56,   4,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  64,   56,   4,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   640,     -1,  64,   56,   4,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641,     -1,  64,   56,   0,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     1,          0,   16,    0,   753,     -1, 100,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   753,     -1, 100,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   754, 0x1022, 101,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   755,     -1,  97,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   756,     -1, 102,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   757, 0x3027, 103,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   758,     -1, 103,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_62_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   759, 0x1022,  99,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   760,     -1,  99,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   761,     -1,  99,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   762, 0x1022,  99,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   763,     -1,  99,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   764,     -1,  99,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_62_loop ),
};

/* own 63: pl29_sp77 */
const Sint32 pl29_own_63[] = {
#ifdef CVS2_REV2
	CG_FRAME(     3,          0,    0,    0,   757,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   765,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     3,          0,    0,    0,   757,     -1, 103,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   765,     -1, 103,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 pl29_own_63_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_own_63_loop ),
};

/* own 64: pl29_sp78 */
const Sint32 pl29_own_64[] = {
#ifdef CVS2_REV2
	CG_FRAME(    10,          0,    0,    0,   397, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(    10,          0,    0,    0,   397, 0x1440,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   767,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   768,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 65: pl29_sp80 */
const Sint32 pl29_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   915,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   916, 0x303d,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   916,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_65_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   419,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   420, 0x1436, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424, 0x1437, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   425,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   426,     -1, 114,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_65_loop ),
};

/* own 66: pl29_sp90 */
const Sint32 pl29_own_66[] = {
	CG_FRAME(     7,          0,    0,    1,   882, 0x300f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   883,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   917,     -1, 143,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   918, 0x1022, 143,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   919,     -1, 144,   69,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     4,          0,    0,    0,   919,     -1, 144,   70,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   920,     -1, 144,   71,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   920, 0x3027, 144,   71,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     4,          0,    0,    0,   920,     -1, 144,   70,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     4,          0,    0,    0,   921,     -1, 145,   71,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     4,          0,    0,    0,   921,     -1, 145,   72,   4,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   922,     -1, 145,    0,   4,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   923,     -1, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   924,     -1, 145,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    2,   925,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   927,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   928,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(    24,          0,    0,    0,   929,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   930,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   744,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     6,          0,    0,    0,   926,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   927,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   928,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(    24,          0,    0,    0,   929,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     6,          0,    0,    0,   930,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   744,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   745,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    8,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_00 ),
};

/* own 67: pl29_sp84 */
const Sint32 pl29_own_67[] = {
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    0,    0,   911,     -1, 146,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   912,     -1, 146,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   913,     -1, 146,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   914,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     6,          0,    0,    0,   911,     -1, 146,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   912,     -1, 146,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   913,     -1, 146,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   914,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   618,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

/* own 68: pl29_sp84 */
const Sint32 pl29_own_68[] = {
	CG_FRAME(     4,          0,    1,    0,   913,     -1, 146,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   914,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   617,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   618,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_00 ),
};

const Sint32 pl29_own_69[] = {
	CG_FRAME(     1,          0,    0,    0,   575, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   575, 0x1020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   576,     -1,  28,   61,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   577,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_70[] = {
	CG_FRAME(     2,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   581, 0x3009,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   581, 0x1022,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   582,     -1,  33,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   583,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   584,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   585,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   586,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   587,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   588,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   589,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   590,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_71[] = {
	CG_FRAME(     2,          0,    0,    0,   607,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609, 0x300a,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609, 0x1022,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   610,     -1,  37,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   611,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   612,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   613,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   614,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   615,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   616,     -1,  39,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   617,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   618,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_72[] = {
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   592, 0x3026,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   592, 0x1023,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   593,     -1,  41,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   594,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   595,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   596,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_73[] = {
	CG_FRAME(     2,          0,    0,    0,   597,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   619, 0x3009,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   619, 0x1023,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   620,     -1,  43,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   621,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   622,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   603,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   596,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_74[] = {
	CG_FRAME(     1,          0,    0,    0,   623,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   625, 0x300a,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   625, 0x1025,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   626,     -1,  53,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   627,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   628,     -1,  54,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   629,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   630,     -1,  55,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   603,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   596,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_75[] = {
	CG_FRAME(     3,          0,    0,    0,   700,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   701,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   702, 0x3025,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   702, 0x1021,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   703,     -1,  60,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   704,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   705,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   706,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   707,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   708,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   634,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_76[] = {
	CG_FRAME(     2,          0,    0,    0,   635,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   637, 0x3026,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   637, 0x1022,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   638,     -1,  64,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    1,   639,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   640,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   641,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   642,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   643,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   644,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   645,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   646,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 77: pl29_spb0 */
const Sint32 pl29_own_77[] = {
	CG_FRAME(     1,          0,    0,    0,   779,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   769,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   770, 0x301b,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   771, 0x1022,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_own_77_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   772,     -1, 107,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   773,     -1, 107,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   773,     -1, 107,   77,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_own_77_loop ),
};

/* own 0: pl29_spa0 */
const Sint32 pl29_own_00[] = {
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   462, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   575, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   576,     -1,  28,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   577,     -1,  28,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   578,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   604, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   605,     -1,  29,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   606,     -1,  29,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   579,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   575, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   576,     -1,  28,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   577,     -1,  28,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691, 0x1221,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   692,     -1,  32,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   693,     -1,  32,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   694,     -1,  32,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   695,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581, 0x1322,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   582,     -1,  33,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   583,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   584,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   585,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   586,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   607,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609, 0x1322,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   610,     -1,  37,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   613,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   614,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl29_nml_71[] = {
	CG_FRAME(     3,          0,    0,    0,   607,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609, 0x1322,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   610,     -1,  37,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   613,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   614,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   591,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592, 0x1123,  41,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,  41,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594,     -1,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   597,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   619, 0x1123,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   620,     -1,  43,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   621,     -1,  43,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   603,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   591,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592, 0x1224,  41,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   593,     -1,  41,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   594,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   696, 0x1224,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  46,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   698,     -1,  46,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598, 0x1325,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   599,     -1,  49,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600,     -1,  49,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   601,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   602,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl29_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   597,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598, 0x1325,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   599,     -1,  49,   85,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600,     -1,  49,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   601,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   602,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   623,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   624,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   625, 0x1325,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   626,     -1,  53,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   627,     -1,  53,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   628,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   630,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,  44,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   631, 0x1120,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   632,     -1,  57,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   633,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   634,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   700,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   701, 0x1221,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   702,     -1,  59,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   703,     -1,  60,   31,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  60,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   705,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   706,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   707,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   708,     -1,  61,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   709,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   635,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   636,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   638, 0x1322,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   639,     -1,  64,   15,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   640,     -1,  64,   15,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   641,     -1,  64,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   642,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   645,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   646,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   647, 0x1123,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   648,     -1,  70,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   649,     -1,  70,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   650,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   651,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   710,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   711, 0x1224,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712,     -1,  72,   17,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   713,     -1,  72,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   714,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   715,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   716,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   717,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   652,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   653, 0x1325,  76,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   654,     -1,  77,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   655,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   656,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   661, 0x1221,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   662,     -1,  80,   19,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,  80,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,  80,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,  80,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,  80,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   392,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   665,     -1,  80,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   666, 0x1221,  80,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,  81,   20,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   668,     -1,  81,   20,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   3,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   391,     -1,   3,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   665,     -1,  80,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   666, 0x1322,  80,    0,   0,    29,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,  81,   21,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,  81,   21,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   3,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   391,     -1,   3,    0,   3,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_21[] = {
	CG_FRAME(     5,          0,    0,    0,   670, 0x1224,   3,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   671,     -1,  82,   22,   4,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,  82,   22,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,  82,   22,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,  82,   22,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,  82,   22,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   721,     -1,   3,    0,   3,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   721,     -1,   3,    0,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,   670, 0x1224,   3,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   671,     -1,  82,   23,   0,    53,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   672,     -1,  82,   23,   0,    52,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   721,     -1,   3,    0,   3,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   721,     -1,   3,    0,   0,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   674,     -1,  83,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675, 0x1325,  83,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676,     -1,  84,   24,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   677,     -1,  84,   24,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   678,     -1,   3,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   679,     -1,   3,    0,   3,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_nml_51 ),
};

const Sint32 pl29_atck_30[] = {
	CG_FRAME(     4,          0,    0,    1,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   681,     -1,  85,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   682,     -1,  85,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   683,     -1,  85,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   684,     -1,  86,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685, 0x1224,  86,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   686,     -1,  87,   32,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,   687,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   688,     -1,  88,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   689,     -1,  89,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,  89,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     2,          0,    0,    0,   687,     -1,  88,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   688,     -1,  88,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   689,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,  89,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

const Sint32 *const pl29_ef_tbl[] = {
	pl29_ef_00, pl29_ef_01, pl29_ef_02, pl29_ef_03, pl29_ef_03, pl29_ef_05,
	pl29_ef_06, pl29_ef_07, pl29_ef_08, pl29_ef_09, pl29_ef_10, pl29_ef_11,
	pl29_ef_12, pl29_ef_13, pl29_ef_14, pl29_ef_15, pl29_ef_16, pl29_ef_17,
	pl29_ef_18, pl29_ef_19, pl29_ef_20, pl29_ef_21, pl29_ef_22, pl29_ef_23,
	pl29_ef_24, pl29_ef_25, pl29_ef_26, pl29_ef_27, pl29_ef_28, pl29_ef_29,
	pl29_ef_30, pl29_ef_31, pl29_ef_32, pl29_ef_33, pl29_ef_34, pl29_ef_00,
	0,
};

const Sint32 pl29_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_01[] = {
	CG_EF_FRAME(    16,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_02[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
};

const Sint32 pl29_ef_23[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    90,     -1 ),
	CG_NEXT( pl29_ef_02 ),
};

const Sint32 pl29_ef_03[] = {
	CG_EF_FRAME(     0,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     7,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   133,     -1 ),
};

const Sint32 pl29_ef_06[] = {
	CG_EF_FRAME(     0,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_08[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   196,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   197,     -1 ),
	CG_EF_FRAME(     0,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_09[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   184,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_10[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   171,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   172,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_11[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   174,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   175,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   176,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   177,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   178,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   179,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   181,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_12[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_13[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   198,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   199,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   200,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   201,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   202,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   203,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   204,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   205,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   206,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   207,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_14[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   208,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   209,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   210,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   211,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   212,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   213,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   214,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   215,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   216,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   217,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_15[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   258,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   259,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   260,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   261,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   262,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   263,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   264,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   265,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   266,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_16[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   218,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   219,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   220,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   221,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   222,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   223,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   224,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   225,     -1 ),
	CG_NEXT( pl29_ef_16 ),
};

const Sint32 pl29_ef_17[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   324,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   325,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   326,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   327,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   328,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   329,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   330,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_18[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   313,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   314,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   315,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   316,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   317,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   318,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   319,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   320,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   321,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   322,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   323,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_19[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   331, 0x302f ),
	CG_EF_FRAME(     4,          0,    0,    0,   332,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   333,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   334, 0x302b ),
	CG_EF_FRAME(     5,          0,    0,    0,   335,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   336,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   337,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   338,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   339,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   340,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   341,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_20[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   531,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   532,     -1 ),
};

const Sint32 pl29_ef_20_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   533,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   534,     -1 ),
	CG_NEXT( pl29_ef_20_loop ),
};

const Sint32 pl29_ef_21[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   535,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   536,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   537,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   538,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   539,     -1 ),
	CG_EF_FRAME(    16,  FRAME_END,    0,    0,   540,     -1 ),
};

const Sint32 pl29_ef_22[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   342,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   343,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   344,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   345,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   346,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   347,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   348,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   349,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_24[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   226,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   227,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   228,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   229,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   230,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   231,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   232,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   233,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   234,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   235,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   236,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   237,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_25[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   238,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   239,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   240,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   241,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   242,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   243,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   244,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   245,     -1 ),
	CG_NEXT( pl29_ef_25 ),
};

const Sint32 pl29_ef_26[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   246,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   247,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   248,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   249,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   250,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   251,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   252,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   253,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   254,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   255,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   256,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   257,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_27[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   269,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   270,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   271,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   272,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   273,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   274,     -1 ),
	CG_NEXT( pl29_ef_27 ),
};

const Sint32 pl29_ef_28[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   275,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   276,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   277,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   278,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   279,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   280,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   281,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   282,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_29[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   283,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   284,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   285,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   286,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   287,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   288,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   289,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   290,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   291,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   292,     -1 ),
	CG_NEXT( pl29_ef_29 ),
};

const Sint32 pl29_ef_30[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   293,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   294,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   295,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   296,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   297,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_31[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   299,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   300,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   301,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   302,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   307,     -1 ),
	CG_NEXT( pl29_ef_31 ),
};

const Sint32 pl29_ef_32[] = {
	CG_FRAME(     4,          0,    0,    0,   308,     -1,   4,    0,   0,     0,  53,     1,  -1,      255,     4,      0,    0,     0 ),
	CG_FRAME(    54,          1,   -1,   -1,     4, 0x0000,  55,    1, 255,    -1,   4,     0,   0,        0,    56,      1,  255,   255 ),
	0x000040ff,
	0xffffffff,
	0x00000002,
};

const Sint32 pl29_ef_33[] = {
	CG_FRAME(     1,          0,    0,    0,   134,     -1,   1,    0,   0,     0, 135,     0,  -1,      255,     1,      0,    0,     0 ),
	CG_FRAME(  -120,          0,   -1,   -1,     1, 0x0000, 137,    0, 255,    -1,   1,     0,   0,        0,   138,      0,  255,   255 ),
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   2,    0,   0,     0, 140,     0,  -1,      255,     2,      0,    0,     0 ),
	CG_FRAME(  -115,          0,   -1,   -1,     2, 0x0000, 142,    0, 255,    -1,   2,     0,   0,        0,   143,      0,  255,   255 ),
	CG_FRAME(     3,          0,    0,    0,   144,     -1,   3,    0,   0,     0, 145,     0,  -1,      255,     3,      0,    0,     0 ),
	CG_FRAME(  -110,          0,   -1,   -1,     3, 0x0000, 147,    0, 255,    -1,   3,     0,   0,        0,   148,      0,  255,   255 ),
	CG_EF_FRAME(     3,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl29_ef_34[] = {
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   3,    0,   0,     0, 116,     0,  -1,      255,     2,      0,    0,     0 ),
	CG_FRAME(   117,          0,   -1,   -1,     3, 0x0000, 118,    0, 255,    -1,   4,     0,   0,        0,   119,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   4,    0,   0,     0, 121,     0,  -1,      255,     4,     64,    0,     0 ),
	0xffff007a,
};

const Sint32 pl29_shot_tbl[] = {
	( Sint32 )pl29_shot_00,
	( Sint32 )pl29_shot_01,
	( Sint32 )pl29_shot_02,
	( Sint32 )pl29_shot_03,
	( Sint32 )pl29_shot_04,
	( Sint32 )pl29_shot_05,
	( Sint32 )pl29_shot_06,
	( Sint32 )pl29_shot_07,
	( Sint32 )pl29_shot_08,
	( Sint32 )pl29_shot_09,
	( Sint32 )pl29_shot_10,
	( Sint32 )0,
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   111,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   112,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   113,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   114,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   110,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_shot_00_loop ),
};

const Sint32 pl29_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   4,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   111,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   112,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   113,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   114,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   110,     -1,   4,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_shot_01_loop ),
};

const Sint32 pl29_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   111,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   112,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   113,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   114,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   111,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   112,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl29_shot_02_loop ),
};

const Sint32 pl29_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    99,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   100,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   101,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   102,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   104,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   106,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_04[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    9,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_05[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   10,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_06[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   11,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_07[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   12,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_08[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   13,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_09[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   14,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_shot_10[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl29_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

/* Haohmaru (fighter 43): the animations, PL2B_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl2b_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl2b_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl2b.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl2b_GROUP_tbl     a group's animations
   pl2b_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl2b_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl2b_shot_NN, pl2b_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl2b_unused_NN     frames that nothing reaches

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

extern const Sint32 pl2b_nml_50[], pl2b_nml_00[], pl2b_nml_01[], pl2b_nml_04[], pl2b_nml_05[], pl2b_nml_06[],
	pl2b_nml_06_loop[], pl2b_nml_07[], pl2b_nml_08[], pl2b_nml_09[], pl2b_nml_09_loop[], pl2b_nml_10[],
	pl2b_nml_11[], pl2b_nml_12[], pl2b_nml_12_loop[], pl2b_nml_13[], pl2b_nml_14[], pl2b_nml_15[],
	pl2b_nml_15_loop[], pl2b_nml_02[], pl2b_nml_03[], pl2b_nml_16[], pl2b_nml_16_loop[], pl2b_nml_17[],
	pl2b_nml_17_loop[], pl2b_nml_18[], pl2b_nml_51[], pl2b_nml_51_loop[], pl2b_nml_19[], pl2b_nml_19_loop[],
	pl2b_nml_20[], pl2b_nml_20_loop[], pl2b_nml_37[], pl2b_nml_37_loop[], pl2b_nml_38[], pl2b_nml_21[],
	pl2b_nml_22[], pl2b_nml_23[], pl2b_nml_23_loop[], pl2b_nml_24[], pl2b_nml_25[], pl2b_nml_26[],
	pl2b_nml_26_loop[], pl2b_nml_27[], pl2b_nml_28[], pl2b_nml_29[], pl2b_nml_29_loop[], pl2b_nml_64[],
	pl2b_nml_65[], pl2b_nml_66[], pl2b_nml_69[], pl2b_nml_70[], pl2b_nml_30[], pl2b_nml_30_loop[],
	pl2b_nml_31[], pl2b_nml_31_loop[], pl2b_nml_62[], pl2b_nml_62_loop[], pl2b_nml_32[], pl2b_nml_34[],
	pl2b_nml_54[], pl2b_nml_56[], pl2b_nml_33[], pl2b_nml_35[], pl2b_nml_36[], pl2b_nml_36_loop[],
	pl2b_nml_82[], pl2b_nml_80[], pl2b_nml_81[], pl2b_nml_39[], pl2b_nml_39_loop[], pl2b_nml_40[],
	pl2b_nml_44[], pl2b_nml_45[], pl2b_nml_42[], pl2b_dm_00[], pl2b_dm_01[], pl2b_dm_01_loop[], pl2b_dm_02[],
	pl2b_dm_02_loop[], pl2b_dm_03[], pl2b_dm_03_loop[], pl2b_dm_04[], pl2b_dm_04_loop[], pl2b_dm_05[],
	pl2b_dm_05_loop[], pl2b_dm_06[], pl2b_dm_06_loop[], pl2b_dm_07[], pl2b_dm_07_loop[], pl2b_dm_08[],
	pl2b_dm_08_loop[], pl2b_dm_09[], pl2b_dm_09_loop[], pl2b_dm_34[], pl2b_dm_19[], pl2b_dm_19_loop[],
	pl2b_dm_20[], pl2b_dm_20_loop[], pl2b_dm_21[], pl2b_dm_22[], pl2b_dm_27[], pl2b_dm_32[], pl2b_dm_32_loop[],
	pl2b_dm_33[], pl2b_dm_33_loop[], pl2b_nml_67[], pl2b_nml_67_loop[], pl2b_nml_68[], pl2b_nml_61[],
	pl2b_nml_52[], pl2b_dm_44[], pl2b_dm_35[], pl2b_dm_45[], pl2b_dm_23[], pl2b_dm_46[], pl2b_dm_36[],
	pl2b_dm_37[], pl2b_dm_39[], pl2b_dm_41[], pl2b_dm_42[], pl2b_dm_24[], pl2b_dm_24_loop[], pl2b_dm_26[],
	pl2b_dm_25[], pl2b_dm_25_loop[], pl2b_dm_47[], pl2b_dm_47_loop[], pl2b_dm_48[], pl2b_dm_48_loop[],
	pl2b_own_01[], pl2b_own_02[], pl2b_own_03[], pl2b_own_04[], pl2b_own_05[], pl2b_own_06[], pl2b_own_07[],
	pl2b_own_08[], pl2b_own_31[], pl2b_own_09[], pl2b_own_12[], pl2b_own_13[], pl2b_own_14[], pl2b_own_15[],
	pl2b_own_16[], pl2b_own_17[], pl2b_own_18[], pl2b_own_19[], pl2b_own_20[], pl2b_own_21[],
	pl2b_own_21_loop[], pl2b_own_22[], pl2b_own_22_loop[], pl2b_own_23[], pl2b_own_23_loop[], pl2b_own_24[],
	pl2b_own_25[], pl2b_own_26[], pl2b_own_27[], pl2b_own_30[], pl2b_own_00[], pl2b_unused_00[],
	pl2b_atck_00[], pl2b_atck_02[], pl2b_nml_71[], pl2b_atck_03[], pl2b_atck_04[], pl2b_atck_31[],
	pl2b_atck_05[], pl2b_atck_30[], pl2b_atck_06[], pl2b_atck_08[], pl2b_atck_09[], pl2b_atck_10[],
	pl2b_atck_11[], pl2b_nml_72[], pl2b_atck_12[], pl2b_atck_13[], pl2b_atck_14[], pl2b_atck_15[],
	pl2b_atck_16[], pl2b_atck_17[], pl2b_atck_18[], pl2b_atck_19[], pl2b_atck_19_loop[],
	pl2b_atck_19_loop_loop[], pl2b_atck_20[], pl2b_atck_21[], pl2b_atck_22[], pl2b_atck_23[], pl2b_ef_00[],
	pl2b_ef_07[], pl2b_ef_08[], pl2b_ef_14[], pl2b_ef_15[], pl2b_ef_16[], pl2b_ef_20[], pl2b_ef_21[],
	pl2b_ef_22[], pl2b_ef_24[], pl2b_ef_25[], pl2b_ef_26[], pl2b_ef_30[], pl2b_ef_40[], pl2b_ef_44[],
	pl2b_ef_50[], pl2b_ef_51[], pl2b_ef_52[], pl2b_ef_53[], pl2b_ef_54[], pl2b_ef_55[], pl2b_ef_56[],
	pl2b_ef_57[], pl2b_ef_58[], pl2b_ef_59[], pl2b_ef_60[], pl2b_ef_61[], pl2b_ef_62[], pl2b_ef_63[],
	pl2b_ef_64[], pl2b_ef_65[], pl2b_ef_66[], pl2b_ef_67[], pl2b_ef_68[], pl2b_ef_69[], pl2b_ef_70[],
	pl2b_ef_71[], pl2b_ef_72[], pl2b_ef_73[], pl2b_ef_74[], pl2b_ef_75[], pl2b_ef_76[], pl2b_ef_77[],
	pl2b_ef_78[], pl2b_ef_79[], pl2b_ef_80[], pl2b_ef_81[], pl2b_ef_82[], pl2b_ef_83[], pl2b_ef_84[],
	pl2b_ef_85[], pl2b_ef_86[], pl2b_ef_87[], pl2b_ef_90[], pl2b_ef_91[], pl2b_ef_92[], pl2b_ef_96[],
	pl2b_ef_97[], pl2b_ef_102[], pl2b_ef_103[], pl2b_ef_104[], pl2b_shot_00[], pl2b_shot_00_loop[],
	pl2b_shot_01[], pl2b_shot_01_loop[], pl2b_shot_02[], pl2b_shot_02_loop[], pl2b_shot_03[], pl2b_shot_04[],
	pl2b_unused_01[];
extern const Sint32 *const pl2b_unk_04[], *const pl2b_nml_tbl[], *const pl2b_own_tbl[], *const pl2b_atck_tbl[],
	*const pl2b_dm_tbl[], *const pl2b_ef_tbl[], *const pl2b_shot_tbl[];
extern const Sint32 *const *const pl2b_grp_tbl[];
extern const void *const pl2b_char_head[];

const void *const pl2b_char_head[] = {
	pl2b_grp_tbl, pl2b_unk_04, pl2b_shot_tbl, pl2b_ef_tbl,
};

const Sint32 *const pl2b_unk_04[] = {
	pl2b_own_01, pl2b_own_02, 0,
};

const Sint32 *const *const pl2b_grp_tbl[] = {
	pl2b_nml_tbl, pl2b_dm_tbl, pl2b_own_tbl, pl2b_atck_tbl, pl2b_nml_tbl, pl2b_dm_tbl,
	pl2b_own_tbl, pl2b_atck_tbl, pl2b_nml_tbl, pl2b_dm_tbl, pl2b_own_tbl, pl2b_atck_tbl,
};

const Sint32 *const pl2b_nml_tbl[] = {
	pl2b_nml_00, pl2b_nml_01, pl2b_nml_02, pl2b_nml_03, pl2b_nml_04, pl2b_nml_05,
	pl2b_nml_06, pl2b_nml_07, pl2b_nml_08, pl2b_nml_09, pl2b_nml_10, pl2b_nml_11,
	pl2b_nml_12, pl2b_nml_13, pl2b_nml_14, pl2b_nml_15, pl2b_nml_16, pl2b_nml_17,
	pl2b_nml_18, pl2b_nml_19, pl2b_nml_20, pl2b_nml_21, pl2b_nml_22, pl2b_nml_23,
	pl2b_nml_24, pl2b_nml_25, pl2b_nml_26, pl2b_nml_27, pl2b_nml_28, pl2b_nml_29,
	pl2b_nml_30, pl2b_nml_31, pl2b_nml_32, pl2b_nml_33, pl2b_nml_34, pl2b_nml_35,
	pl2b_nml_36, pl2b_nml_37, pl2b_nml_38, pl2b_nml_39, pl2b_nml_40, pl2b_nml_02,
	pl2b_nml_42, pl2b_nml_42, pl2b_nml_44, pl2b_nml_45, pl2b_nml_44, pl2b_nml_45,
	pl2b_nml_44, pl2b_nml_45, pl2b_nml_50, pl2b_nml_51, pl2b_nml_52, pl2b_nml_52,
	pl2b_nml_54, pl2b_nml_54, pl2b_nml_56, pl2b_nml_56, pl2b_nml_50, pl2b_nml_50,
	pl2b_nml_00, pl2b_nml_61, pl2b_nml_62, pl2b_nml_00, pl2b_nml_64, pl2b_nml_65,
	pl2b_nml_66, pl2b_nml_67, pl2b_nml_68, pl2b_nml_69, pl2b_nml_70, pl2b_nml_71,
	pl2b_nml_72, pl2b_nml_00, pl2b_nml_00, pl2b_nml_00, pl2b_nml_00, pl2b_nml_00,
	pl2b_nml_00, pl2b_nml_00, pl2b_nml_80, pl2b_nml_81, pl2b_nml_82, 0,
};

const Sint32 *const pl2b_own_tbl[] = {
	pl2b_own_00, pl2b_own_01, pl2b_own_02, pl2b_own_03, pl2b_own_04, pl2b_own_05,
	pl2b_own_06, pl2b_own_07, pl2b_own_08, pl2b_own_09, pl2b_own_09, pl2b_own_09,
	pl2b_own_12, pl2b_own_13, pl2b_own_14, pl2b_own_15, pl2b_own_16, pl2b_own_17,
	pl2b_own_18, pl2b_own_19, pl2b_own_20, pl2b_own_21, pl2b_own_22, pl2b_own_23,
	pl2b_own_24, pl2b_own_25, pl2b_own_26, pl2b_own_27, pl2b_own_27, pl2b_own_27,
	pl2b_own_30, pl2b_own_31, pl2b_own_09, 0,
};

const Sint32 *const pl2b_atck_tbl[] = {
	pl2b_atck_00, pl2b_atck_00, pl2b_atck_02, pl2b_atck_03, pl2b_atck_04, pl2b_atck_05,
	pl2b_atck_06, pl2b_atck_06, pl2b_atck_08, pl2b_atck_09, pl2b_atck_10, pl2b_atck_11,
	pl2b_atck_12, pl2b_atck_13, pl2b_atck_14, pl2b_atck_15, pl2b_atck_16, pl2b_atck_17,
	pl2b_atck_18, pl2b_atck_19, pl2b_atck_20, pl2b_atck_21, pl2b_atck_22, pl2b_atck_23,
	pl2b_atck_18, pl2b_atck_19, pl2b_atck_20, pl2b_atck_21, pl2b_atck_22, pl2b_atck_23,
	pl2b_atck_30, pl2b_atck_31, 0,
};

const Sint32 *const pl2b_dm_tbl[] = {
	pl2b_dm_00, pl2b_dm_01, pl2b_dm_02, pl2b_dm_03, pl2b_dm_04, pl2b_dm_05,
	pl2b_dm_06, pl2b_dm_07, pl2b_dm_08, pl2b_dm_09, pl2b_nml_21, pl2b_nml_22,
	pl2b_nml_23, pl2b_nml_24, pl2b_nml_25, pl2b_nml_26, pl2b_nml_27, pl2b_nml_28,
	pl2b_nml_29, pl2b_dm_19, pl2b_dm_20, pl2b_dm_21, pl2b_dm_22, pl2b_dm_23,
	pl2b_dm_24, pl2b_dm_25, pl2b_dm_26, pl2b_dm_27, pl2b_dm_19, pl2b_dm_21,
	pl2b_nml_30, pl2b_nml_31, pl2b_dm_32, pl2b_dm_33, pl2b_dm_34, pl2b_dm_35,
	pl2b_dm_36, pl2b_dm_37, pl2b_dm_37, pl2b_dm_39, pl2b_dm_39, pl2b_dm_41,
	pl2b_dm_42, pl2b_nml_52, pl2b_dm_44, pl2b_dm_45, pl2b_dm_46, pl2b_dm_47,
	pl2b_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl2b_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,       88,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 0: pl2b_win0, pl2b_appear4, pl2b_appear12, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl2b_nml_00[] = {
	CG_FRAME(    16,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144, 0x3031,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl2b_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl2b_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   166,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl2b_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   202,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl2b_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl2b_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_15_loop ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl2b_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl2b_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl2b_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl2b_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl2b_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,   183,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   184,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   185,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   186,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   187,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   188,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   189,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl2b_nml_51[] = {
	CG_FRAME(     5,          0,    0,    0,   190,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_51_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_51_loop ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl2b_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,   193,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   194,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   198,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   190,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl2b_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,   199,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   200,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   190,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_20_loop ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl2b_nml_37[] = {
	CG_FRAME(     3,          0,    0,    0,   221,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_37_loop[] = {
	CG_FRAME(     7,          0,    0,    0,   228,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   231,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   232, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   233,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_37_loop ),
};

/* nml 38: rate_run1 */
const Sint32 pl2b_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   224,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   227,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2b_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl2b_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2b_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2b_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl2b_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2b_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl2b_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   414,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   415,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl2b_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   415,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   414,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   414,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_29_loop ),
};

const Sint32 pl2b_nml_64[] = {
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_65[] = {
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   411,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   410,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_66[] = {
	CG_FRAME(     4,          0,    0,    0,   412,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   413,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   412,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl2b_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl2b_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl2b_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl2b_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   141,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_31_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl2b_nml_62[] = {
	CG_FRAME(     4,          0,  -32,    1,   249,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   436,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl2b_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl2b_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 54: pl_move20; nml 55: pl_move20 */
const Sint32 pl2b_nml_54[] = {
	CG_FRAME(     2,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl2b_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl2b_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl2b_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 36: pl2b_appear0 */
const Sint32 pl2b_nml_36[] = {
	CG_FRAME(     5,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   294, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_36_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_36_loop ),
};

/* nml 82: pl2b_appear3 */
const Sint32 pl2b_nml_82[] = {
	CG_FRAME(     5,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 80: pl2b_appear10 */
const Sint32 pl2b_nml_80[] = {
	CG_FRAME(     8,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   361,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   366,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   367,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   368,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   369,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   370,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   373,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   376,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   377,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   381,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   382,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   383,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   384,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   385,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395, 0x3027,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   397,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   398,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   400,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   403,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   404,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   405,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   406,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   407,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 81: pl2b_appear0 */
const Sint32 pl2b_nml_81[] = {
	CG_FRAME(     8,          0,    0,    0,   265, 0xf006,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl2b_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl2b_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_00 ),
};

/* nml 44: pl2b_win2 (44 + win_pause_no) */
const Sint32 pl2b_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   314, 0xf004,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316, 0x1027,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322, 0x302c,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330, 0x302e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    1,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_45[] = {
	CG_FRAME(     1,          0,    0,    0,   334, 0x1028,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335, 0xf005,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1027,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358, 0x302e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl2b_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   692,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   651,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   652,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   653,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   654,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   655,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   656,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   657,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   688,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   689,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   690,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   691,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   676,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   677,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   678,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   679,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   680,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   683,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   668,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   670,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   665,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_00 ),
};

const Sint32 pl2b_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   651,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   652,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2b_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   651,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_01_loop ),
};

const Sint32 pl2b_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   652,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   653,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   652,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2b_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   651,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl2b_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   653,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   654,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   653,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   652,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2b_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   651,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_03_loop ),
};

const Sint32 pl2b_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   655,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2b_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   655,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2b_dm_04_loop ),
};

const Sint32 pl2b_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   656,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   657,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2b_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   655,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2b_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl2b_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   658,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   657,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   656,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2b_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   655,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2b_dm_06_loop ),
};

const Sint32 pl2b_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   660,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2b_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   660,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2b_dm_07_loop ),
};

const Sint32 pl2b_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   661,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   662,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2b_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   660,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2b_dm_08_loop ),
};

const Sint32 pl2b_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   662,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   663,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   662,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   661,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2b_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   660,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2b_dm_09_loop ),
};

const Sint32 pl2b_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   657,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl2b_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   676,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl2b_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   677,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl2b_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl2b_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
};

const Sint32 pl2b_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   681,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2b_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl2b_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   683,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl2b_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   671,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl2b_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   667,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2b_dm_27 ),
};

const Sint32 pl2b_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   659,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   659,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_32_loop ),
};

const Sint32 pl2b_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   657,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   691,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   689,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   691,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl2b_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   678,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl2b_dm_33_loop ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl2b_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_nml_67_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   245,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   244,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_nml_67_loop ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl2b_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   416,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   416,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   416,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl2b_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   419,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl2b_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   2,    0,  22,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   258,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl2b_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   259,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   260,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   262,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl2b_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   698,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   699,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   668,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   670,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

const Sint32 pl2b_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   664,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   665,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   666,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl2b_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   675,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl2b_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   676,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl2b_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   677,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl2b_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   678,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl2b_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   679,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl2b_dm_42 ),
};

const Sint32 pl2b_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   676,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   195,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl2b_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   687,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   686,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   685,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl2b_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   214,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   202,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl2b_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   692,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   693,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   694, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   695,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   696,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   697,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   671,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   672, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   667,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   214,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   202,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl2b_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   692,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   693,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   694, 0x1441,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   695,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   696,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   697,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   671,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   672, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   667,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_dm_48_loop ),
};

/* own 1: pl2b_nage0 */
const Sint32 pl2b_own_01[] = {
	CG_FRAME(    12,          0,    0,    0,   626,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   627,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   628,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   629,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   630, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   631, 0x1434,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   632, 0x1005,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   633,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   634,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   635,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   636,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   636,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 2: pl2b_nage0 */
const Sint32 pl2b_own_02[] = {
	CG_FRAME(    12,          0,    0,    0,   638,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   639,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   640,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   642,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   644, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   645, 0x1002,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   646,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   647,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   648,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   649,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   650,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
};

/* own 3: pl2b_sp10 (3 + atck_level) */
const Sint32 pl2b_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   577,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   578, 0x3019,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579, 0x1028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   581,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    1,   582, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    3,    0,   583,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   584,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   585,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   586,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   587,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   588,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   589,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   590,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   577,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   578, 0x3019,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579, 0x1028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   581,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    1,   582, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    3,    0,   583,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   584,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   585,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   586,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   587,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   588,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   589,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   590,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   577,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   578, 0x3019,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579, 0x1028,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   581,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    1,   582, 0x3029,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    3,    0,   583,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   584,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   585,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   586,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   587,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   588,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   589,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   590,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl2b_sp00 (6 + atck_level) */
const Sint32 pl2b_own_06[] = {
	CG_FRAME(     4,          0,    0,    1,   600, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   601, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602, 0x3028,   1,   33,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,   34,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     3,          0,    0,    2,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    1,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607, 0x143c,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_07[] = {
	CG_FRAME(     4,          0,    0,    1,   600, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   601, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602, 0x3028,   1,   37,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,   38,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     3,          0,    0,    2,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    1,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607, 0x143c,  53,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_08[] = {
	CG_FRAME(     4,          0,    0,    1,   600, 0x3018,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   601, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602, 0x3028,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     3,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     2,          0,    0,    2,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     3,          0,    0,    1,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     4,          0,    0,    0,   607, 0x143c,  53,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 31: pl2b_sp70 */
const Sint32 pl2b_own_31[] = {
	CG_FRAME(     2,          0,    0,    1,   600, 0x3018,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   601, 0x1022,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602, 0x3028,   1,   67,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,   68,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     3,          0,    0,    2,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    1,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607, 0x143c,  53,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,   70,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: pl2b_sp03 (9 + atck_level); own 32: pl2b_sp73 */
const Sint32 pl2b_own_09[] = {
	CG_FRAME(     5,          0,    0,    0,   614, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl2b_sp20 (12 + atck_level) */
const Sint32 pl2b_own_12[] = {
	CG_FRAME(     2,          0,    0,    1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193, 0x143c,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   195,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522, 0x301b,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_13[] = {
	CG_FRAME(     3,          0,    0,    1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193, 0x143c,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522, 0x301b,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   193, 0x143c,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   194,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522, 0x301b,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   526,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl2b_sp22 (15 + atck_level) */
const Sint32 pl2b_own_15[] = {
	CG_FRAME(     2,          0,    0,    0,   618, 0x302b,  54,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   619,     -1,  54,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   620,     -1,  54,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   621,     -1,  54,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   622,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_16[] = {
	CG_FRAME(     2,          0,    0,    0,   618, 0x302b,  54,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   619,     -1,  54,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   620,     -1,  54,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   621,     -1,  54,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   622,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_17[] = {
	CG_FRAME(     2,          0,    0,    0,   618, 0x302b,  54,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   619,     -1,  54,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   620,     -1,  54,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   621,     -1,  54,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   622,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl2b_sp30 (18 + atck_level) */
const Sint32 pl2b_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   596, 0x301a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   596, 0x301a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_20[] = {
	CG_FRAME(     2,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   596, 0x301a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: pl2b_sp40 (21 + atck_level) */
const Sint32 pl2b_own_21[] = {
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   600, 0x301e,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601, 0x301f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602, 0x3028,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
};

const Sint32 pl2b_own_21_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   84,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   85,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_NEXT( pl2b_own_21_loop ),
};

const Sint32 pl2b_own_22[] = {
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   600, 0x301e,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601, 0x301f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602, 0x3028,   1,   53,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   54,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
};

const Sint32 pl2b_own_22_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,   1,   53,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   54,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   84,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   85,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_NEXT( pl2b_own_22_loop ),
};

const Sint32 pl2b_own_23[] = {
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   600, 0x301e,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601, 0x301f,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   71,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602, 0x3028,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,   72,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   60,   0,     0,   0,     0,   0,        0,     0,      0,   73,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   74,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   75,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   76,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
};

const Sint32 pl2b_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    0,   602,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   1,   60,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   84,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   85,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_NEXT( pl2b_own_23_loop ),
};

/* own 24: pl2b_sp43 (24 + atck_level) */
const Sint32 pl2b_own_24[] = {
	CG_FRAME(     3,          0,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   48,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    1,   603,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   606, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   50,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     6,          0,    0,    0,   607, 0x143c,  53,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_25[] = {
	CG_FRAME(     3,          0,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   53,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    1,   603,     -1,   1,   54,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   606, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   55,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607, 0x143c,  53,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   607,     -1,  53,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   58,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_own_26[] = {
	CG_FRAME(     3,          0,    0,    1,   600,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   601, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   59,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     3,          0,    0,    1,   603,     -1,   1,   60,   0,     0,   0,     0,   0,        0,     0,      0,   80,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   81,     0 ),
	CG_FRAME(     2,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   82,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   83,     0 ),
	CG_FRAME(     2,          0,    0,    1,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   77,     0 ),
	CG_FRAME(     3,          0,    0,    1,   606, 0x3028,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   78,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,   1,   61,   0,     0,   0,     0,   0,        0,     0,      0,   79,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607, 0x143c,  53,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,  53,   63,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,  53,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,  53,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  53,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   610,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   611,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   612,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   613,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl2b_sp46 (27 + atck_level) */
const Sint32 pl2b_own_27[] = {
	CG_FRAME(     8,          0,    0,    0,   614, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl2b_sp50 */
const Sint32 pl2b_own_30[] = {
	CG_FRAME(     1,          0,    0,    0,   576,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   577,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   578, 0x301d,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   579,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   600,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   601, 0x3020,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   602,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   603,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   460,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   461,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,   53,   102 ),
	CG_FRAME(     3,          0,    3,    0,   462,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,   53,   103 ),
	CG_FRAME(     2,          0,    0,    0,   462, 0x302f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,   53,   103 ),
	CG_FRAME(     2,          0,    4,    0,   463,     -1,   1,   66,   6,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,   1,    0,   6,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(    32,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    5,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 0: pl2b_sp60 */
const Sint32 pl2b_own_00[] = {
	CG_FRAME(     5,          0,    0,    0,   263, 0x3010,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   265,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   272,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   274,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   279,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     5,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   422, 0x1126,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  32,    1,   4,     0,   0,     0,   0,        0,     0,      0,  104,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  32,    1,   0,     0,   0,     0,   0,        0,     0,      0,  104,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,  104,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,  104,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540, 0x1227,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  33,    5,   4,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  33,    5,   4,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     8,          0,    0,    0,   545,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl2b_nml_71[] = {
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540, 0x1227,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  33,   72,   4,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  33,   72,   0,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  33,    0,   5,     0,   0,     0,   0,        0,     0,      0,   44,     0 ),
	CG_FRAME(     8,          0,    0,    0,   545,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_03[] = {
	CG_FRAME(     8,          0,    0,    0,   453, 0x1227,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  34,    6,   4,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  34,    6,   4,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  34,    6,   0,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     8,          0,    0,    0,   455,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  35,    9,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  35,    9,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  35,    0,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  35,    0,   5,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  35,    0,   5,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(    16,          0,    0,    0,   433,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_31[] = {
	CG_FRAME(     3,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  35,   75,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  35,   75,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  35,    0,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  35,    0,   5,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  35,    0,   5,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(    16,          0,    0,    0,   433,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   459,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   460,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    2,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    3,    0,   462, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    4,    0,   463,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  36,   10,   4,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  36,    0,   5,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(    20,          0,    0,    0,   465,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   467,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   468,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,   459,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   460,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    2,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    3,    0,   462, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    4,    0,   463,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  36,   71,   4,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,  36,    0,   5,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(    20,          0,    0,    0,   465,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   467,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   468,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_06[] = {
	CG_FRAME(     4,          0,    0,    0,   438, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,  55,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_08[] = {
	CG_FRAME(     4,          0,    0,    0,   472, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   473,     -1,  37,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   552, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    3,    0,   553,     -1,  38,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  38,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    0,   556,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    7,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_10[] = {
	CG_FRAME(     3,          3,    0,    0,   443,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,  39,   11,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,  39,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   447,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_11[] = {
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    3,    0,   481, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482,     -1,  40,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    0,   484,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    5,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl2b_nml_72[] = {
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    3,    0,   481, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482,     -1,  40,   73,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    4,    0,   484,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    5,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   489, 0x1126,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  41,   13,   4,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  41,   13,   4,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  41,    0,   5,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     7,          0,    0,    0,   491,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     6,          0,    0,    0,   492,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,   90,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561, 0x1227,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,   91,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,  42,   15,   4,     0,   0,     0,   0,        0,     0,      0,   92,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563,     -1,  42,    0,   5,     0,   0,     0,   0,        0,     0,      0,   92,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,  42,    0,   5,     0,   0,     0,   0,        0,     0,      0,   92,     0 ),
	CG_FRAME(     8,          0,    0,    0,   564,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,   92,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     3,          0,    0,    0,   494, 0x1328,   2,   74,   4,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  43,   17,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  43,    0,   5,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  43,    0,   5,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  43,    0,   5,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     8,          0,    0,    0,   496,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     8,          0,    0,    0,   497,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   497,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   499,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   501, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   502,     -1,  44,   14,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   503,     -1,  44,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   504,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   505,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,   -1,   166,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   501, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,  44,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   503,     -1,  44,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   504,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   505,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   506,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   508,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   510, 0x1430,  45,   18,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   511,     -1,  45,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   512,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   516,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   517,     -1,  46,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  46,    0,   0,    17,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518, 0x1126,  46,    0,   0,    17,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,  47,   19,   0,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   521,     -1,  46,    0,   3,    37,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_NEXT( pl2b_atck_19_loop ),
};

const Sint32 pl2b_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   569, 0x1227,  46,    0,   0,    29,   0,     0,   0,        0,     0,      0,   96,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,  48,   21,   4,    16,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     2,          0,    0,    0,   571,     -1,  48,   21,   4,     6,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     2,          0,    0,    0,   572,     -1,  48,   21,   4,     7,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     2,          0,    0,    0,   573,     -1,  48,   21,   4,     7,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     2,          0,    0,    0,   572,     -1,  48,    0,   3,     7,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     6,          0,    0,    0,   573,     -1,  48,    0,   3,     7,   0,     0,   0,        0,     0,      0,   97,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   3,    0,   3,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   3,    0,   3,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   3,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_atck_19_loop_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_atck_19_loop_loop ),
};

const Sint32 pl2b_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,   522,     -1,  46,    0,   0,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  46,    0,   0,    15,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524, 0x1328,  46,    0,   0,    21,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  49,   23,   4,    37,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  49,   23,   4,    37,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  49,   23,   4,    37,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  49,    0,   4,    37,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(    12,          0,    0,    0,   526,     -1,  46,    0,   3,    37,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     3,          0,    0,    0,   527,     -1,  46,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  46,    0,   3,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   528,     -1,  46,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_atck_19_loop ),
};

const Sint32 pl2b_atck_21[] = {
	CG_FRAME(     5,          0,    0,    0,   529, 0x1123,  46,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,  50,   20,   4,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,  50,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,  50,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,  50,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,  50,   20,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   533,     -1,  50,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_atck_19_loop ),
};

const Sint32 pl2b_atck_22[] = {
	CG_FRAME(     3,          0,    0,    0,   534,     -1,  46,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535, 0x1325,  46,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  51,   22,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   537,     -1,  51,   22,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   537,     -1,  51,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   538,     -1,  46,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_atck_19_loop ),
};

const Sint32 pl2b_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   534,     -1,  46,    0,   0,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535, 0x1325,  46,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  52,   24,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   537,     -1,  52,   24,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   537,     -1,  52,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   538,     -1,  46,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_atck_19_loop ),
};

const Sint32 *const pl2b_ef_tbl[] = {
	pl2b_ef_00, pl2b_ef_00, pl2b_ef_00, pl2b_ef_00, pl2b_ef_00, pl2b_ef_00,
	pl2b_ef_00, pl2b_ef_07, pl2b_ef_08, pl2b_ef_08, pl2b_ef_08, pl2b_ef_08,
	pl2b_ef_08, pl2b_ef_08, pl2b_ef_14, pl2b_ef_15, pl2b_ef_16, pl2b_ef_16,
	pl2b_ef_16, pl2b_ef_16, pl2b_ef_20, pl2b_ef_21, pl2b_ef_22, pl2b_ef_22,
	pl2b_ef_24, pl2b_ef_25, pl2b_ef_26, pl2b_ef_26, pl2b_ef_26, pl2b_ef_26,
	pl2b_ef_30, pl2b_ef_30, pl2b_ef_30, pl2b_ef_30, pl2b_ef_30, pl2b_ef_30,
	pl2b_ef_30, pl2b_ef_30, pl2b_ef_30, pl2b_ef_30, pl2b_ef_40, pl2b_ef_40,
	pl2b_ef_40, pl2b_ef_40, pl2b_ef_44, pl2b_ef_44, pl2b_ef_44, pl2b_ef_44,
	pl2b_ef_44, pl2b_ef_44, pl2b_ef_50, pl2b_ef_51, pl2b_ef_52, pl2b_ef_53,
	pl2b_ef_54, pl2b_ef_55, pl2b_ef_56, pl2b_ef_57, pl2b_ef_58, pl2b_ef_59,
	pl2b_ef_60, pl2b_ef_61, pl2b_ef_62, pl2b_ef_63, pl2b_ef_64, pl2b_ef_65,
	pl2b_ef_66, pl2b_ef_67, pl2b_ef_68, pl2b_ef_69, pl2b_ef_70, pl2b_ef_71,
	pl2b_ef_72, pl2b_ef_73, pl2b_ef_74, pl2b_ef_75, pl2b_ef_76, pl2b_ef_77,
	pl2b_ef_78, pl2b_ef_79, pl2b_ef_80, pl2b_ef_81, pl2b_ef_82, pl2b_ef_83,
	pl2b_ef_84, pl2b_ef_85, pl2b_ef_86, pl2b_ef_87, pl2b_ef_22, pl2b_ef_22,
	pl2b_ef_90, pl2b_ef_91, pl2b_ef_92, pl2b_ef_92, pl2b_ef_92, pl2b_ef_92,
	pl2b_ef_96, pl2b_ef_97, pl2b_ef_97, pl2b_ef_97, pl2b_ef_97, pl2b_ef_97,
	pl2b_ef_102, pl2b_ef_103, pl2b_ef_104, pl2b_ef_104, pl2b_ef_104, pl2b_ef_104,
	0,
};

const Sint32 pl2b_ef_00[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_08[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    24,     -1 ),
};

const Sint32 pl2b_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl2b_ef_16[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    30,     -1 ),
};

const Sint32 pl2b_ef_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    31,     -1 ),
};

const Sint32 pl2b_ef_22[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl2b_ef_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl2b_ef_26[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_30[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_40[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_44[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_50[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    83,     -1 ),
};

const Sint32 pl2b_ef_51[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   114,     -1 ),
};

const Sint32 pl2b_ef_52[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   120,     -1 ),
};

const Sint32 pl2b_ef_53[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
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
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_54[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   122,     -1 ),
};

const Sint32 pl2b_ef_55[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   123,     -1 ),
};

const Sint32 pl2b_ef_56[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   124,     -1 ),
};

const Sint32 pl2b_ef_57[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   125,     -1 ),
};

const Sint32 pl2b_ef_58[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   126,     -1 ),
};

const Sint32 pl2b_ef_59[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   127,     -1 ),
};

const Sint32 pl2b_ef_60[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   128,     -1 ),
};

const Sint32 pl2b_ef_61[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   129,     -1 ),
};

const Sint32 pl2b_ef_62[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   130,     -1 ),
};

const Sint32 pl2b_ef_63[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   131,     -1 ),
};

const Sint32 pl2b_ef_64[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   132,     -1 ),
};

const Sint32 pl2b_ef_65[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   133,     -1 ),
};

const Sint32 pl2b_ef_66[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   134,     -1 ),
};

const Sint32 pl2b_ef_67[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   135,     -1 ),
};

const Sint32 pl2b_ef_68[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   136,     -1 ),
};

const Sint32 pl2b_ef_69[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   137,     -1 ),
};

const Sint32 pl2b_ef_70[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   138,     -1 ),
};

const Sint32 pl2b_ef_71[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    84,     -1 ),
};

const Sint32 pl2b_ef_72[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    85,     -1 ),
};

const Sint32 pl2b_ef_73[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    86,     -1 ),
};

const Sint32 pl2b_ef_74[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    87,     -1 ),
};

const Sint32 pl2b_ef_75[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    88,     -1 ),
};

const Sint32 pl2b_ef_76[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    89,     -1 ),
};

const Sint32 pl2b_ef_77[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    90,     -1 ),
};

const Sint32 pl2b_ef_78[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    91,     -1 ),
};

const Sint32 pl2b_ef_79[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    92,     -1 ),
};

const Sint32 pl2b_ef_80[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    93,     -1 ),
};

const Sint32 pl2b_ef_81[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl2b_ef_82[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl2b_ef_83[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl2b_ef_84[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl2b_ef_85[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl2b_ef_86[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl2b_ef_87[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_90[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl2b_ef_91[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    49,     -1 ),
};

const Sint32 pl2b_ef_92[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_96[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl2b_ef_97[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2b_ef_102[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1 ),
};

const Sint32 pl2b_ef_103[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1 ),
};

const Sint32 pl2b_ef_104[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 *const pl2b_shot_tbl[] = {
	pl2b_shot_00, pl2b_shot_01, pl2b_shot_02, pl2b_shot_03, pl2b_shot_04, 0,
};

const Sint32 pl2b_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    68,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_shot_00_loop ),
};

const Sint32 pl2b_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    68,     -1,   1,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_shot_01_loop ),
};

const Sint32 pl2b_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    68,     -1,   1,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2b_shot_02_loop ),
};

const Sint32 pl2b_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2b_unused_01[] = {	/* nothing reaches it */
	0x00004002,
	0xffffffff,
	0x00000000,
};

/* Sakura (fighter 11): the animations, PL0B_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl0b_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl0b_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl0b.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl0b_GROUP_tbl     a group's animations
   pl0b_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl0b_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl0b_shot_NN, pl0b_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl0b_unused_NN     frames that nothing reaches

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

extern const Sint32 pl0b_nml_00[], pl0b_nml_01[], pl0b_nml_02[], pl0b_nml_03[], pl0b_nml_04[], pl0b_nml_05[],
	pl0b_nml_06[], pl0b_nml_06_loop[], pl0b_nml_07[], pl0b_nml_08[], pl0b_nml_09[], pl0b_nml_09_loop[],
	pl0b_nml_10[], pl0b_nml_11[], pl0b_nml_12[], pl0b_nml_12_loop[], pl0b_nml_13[], pl0b_nml_14[],
	pl0b_nml_15[], pl0b_nml_15_loop[], pl0b_nml_16[], pl0b_nml_16_loop[], pl0b_nml_17[], pl0b_nml_17_loop[],
	pl0b_nml_18[], pl0b_nml_51[], pl0b_nml_19[], pl0b_nml_19_loop[], pl0b_nml_20[], pl0b_nml_20_loop[],
	pl0b_nml_62[], pl0b_nml_62_loop[], pl0b_nml_32[], pl0b_nml_34[], pl0b_nml_37[], pl0b_nml_38[],
	pl0b_nml_33[], pl0b_nml_35[], pl0b_nml_21[], pl0b_nml_22[], pl0b_nml_23[], pl0b_nml_23_loop[],
	pl0b_nml_24[], pl0b_nml_25[], pl0b_nml_26[], pl0b_nml_26_loop[], pl0b_nml_27[], pl0b_nml_28[],
	pl0b_nml_29[], pl0b_nml_29_loop[], pl0b_nml_64[], pl0b_nml_65[], pl0b_nml_66[], pl0b_nml_30[],
	pl0b_nml_30_loop[], pl0b_nml_31[], pl0b_nml_36[], pl0b_nml_80[], pl0b_nml_80_loop[], pl0b_nml_81[],
	pl0b_nml_81_loop[], pl0b_nml_82[], pl0b_nml_83[], pl0b_nml_84[], pl0b_nml_85[], pl0b_nml_86[],
	pl0b_nml_87[], pl0b_nml_44[], pl0b_nml_44_loop[], pl0b_nml_88[], pl0b_nml_88_loop[], pl0b_nml_89[],
	pl0b_nml_89_loop[], pl0b_nml_45[], pl0b_nml_45_loop[], pl0b_nml_46[], pl0b_nml_46_loop[], pl0b_nml_47[],
	pl0b_nml_47_loop[], pl0b_nml_48[], pl0b_nml_48_loop[], pl0b_nml_49[], pl0b_nml_49_loop[], pl0b_nml_42[],
	pl0b_nml_42_loop[], pl0b_unused_00[], pl0b_nml_39[], pl0b_nml_39_loop[], pl0b_nml_40[], pl0b_dm_00[],
	pl0b_dm_01[], pl0b_dm_01_loop[], pl0b_dm_02[], pl0b_dm_02_loop[], pl0b_dm_03[], pl0b_dm_03_loop[],
	pl0b_dm_04[], pl0b_dm_04_loop[], pl0b_dm_05[], pl0b_dm_05_loop[], pl0b_dm_06[], pl0b_dm_06_loop[],
	pl0b_dm_07[], pl0b_dm_07_loop[], pl0b_dm_08[], pl0b_dm_08_loop[], pl0b_dm_09[], pl0b_dm_09_loop[],
	pl0b_dm_34[], pl0b_dm_19[], pl0b_dm_19_loop[], pl0b_dm_20[], pl0b_dm_21[], pl0b_dm_22[], pl0b_dm_27[],
	pl0b_dm_32[], pl0b_dm_32_loop[], pl0b_dm_33[], pl0b_dm_33_loop[], pl0b_nml_61[], pl0b_nml_52[],
	pl0b_dm_44[], pl0b_dm_35[], pl0b_dm_45[], pl0b_dm_23[], pl0b_dm_23_loop[], pl0b_dm_36[], pl0b_dm_37[],
	pl0b_dm_39[], pl0b_dm_41[], pl0b_dm_42[], pl0b_dm_46[], pl0b_dm_24[], pl0b_dm_24_loop[], pl0b_dm_26[],
	pl0b_dm_25[], pl0b_dm_25_loop[], pl0b_dm_47[], pl0b_dm_47_loop[], pl0b_dm_48[], pl0b_dm_48_loop[],
	pl0b_atck_00[], pl0b_atck_00_loop[], pl0b_atck_02[], pl0b_atck_02_loop[], pl0b_atck_03[],
	pl0b_atck_03_loop[], pl0b_atck_04[], pl0b_atck_04_loop[], pl0b_atck_05[], pl0b_atck_05_loop[],
	pl0b_atck_06[], pl0b_atck_06_loop[], pl0b_atck_08[], pl0b_atck_08_loop[], pl0b_atck_10[],
	pl0b_atck_10_loop[], pl0b_atck_11[], pl0b_atck_11_loop[], pl0b_atck_12[], pl0b_atck_12_loop[],
	pl0b_atck_13[], pl0b_atck_13_loop[], pl0b_atck_14[], pl0b_atck_14_loop[], pl0b_atck_15[],
	pl0b_atck_15_loop[], pl0b_atck_16[], pl0b_atck_16_loop[], pl0b_atck_17[], pl0b_atck_17_loop[],
	pl0b_atck_18[], pl0b_atck_19[], pl0b_atck_20[], pl0b_atck_21[], pl0b_atck_22[], pl0b_atck_23[],
	pl0b_unused_01[], pl0b_nml_71[], pl0b_nml_72[], pl0b_nml_54[], pl0b_nml_55[], pl0b_nml_56[], pl0b_own_46[],
	pl0b_own_02[], pl0b_own_02_loop[], pl0b_own_03[], pl0b_own_03_loop[], pl0b_own_04[], pl0b_own_04_loop[],
	pl0b_own_05[], pl0b_own_05_loop[], pl0b_own_06[], pl0b_own_06_loop[], pl0b_own_07[], pl0b_own_07_loop[],
	pl0b_own_08[], pl0b_own_08_loop[], pl0b_atck_30[], pl0b_atck_30_loop[], pl0b_nml_67[], pl0b_nml_68[],
	pl0b_nml_69[], pl0b_nml_70[], pl0b_own_00[], pl0b_own_00_loop[], pl0b_own_10[], pl0b_own_10_loop[],
	pl0b_own_11[], pl0b_own_11_loop[], pl0b_own_12[], pl0b_own_12_loop[], pl0b_own_01[], pl0b_own_01_loop[],
	pl0b_own_74[], pl0b_own_74_loop[], pl0b_own_75[], pl0b_own_75_loop[], pl0b_own_14[], pl0b_own_15[],
	pl0b_own_16[], pl0b_own_17[], pl0b_own_18[], pl0b_own_18_loop[], pl0b_own_19[], pl0b_own_19_loop[],
	pl0b_own_20[], pl0b_own_20_loop[], pl0b_own_53[], pl0b_own_53_loop[], pl0b_own_82[], pl0b_own_82_loop[],
	pl0b_own_83[], pl0b_own_83_loop[], pl0b_own_84[], pl0b_own_84_loop[], pl0b_own_76[], pl0b_own_76_loop[],
	pl0b_own_77[], pl0b_own_78[], pl0b_own_57[], pl0b_own_57_loop[], pl0b_own_58[], pl0b_own_58_loop[],
	pl0b_own_79[], pl0b_own_79_loop[], pl0b_own_80[], pl0b_own_80_loop[], pl0b_own_60[], pl0b_own_60_loop[],
	pl0b_own_61[], pl0b_own_61_loop[], pl0b_own_62[], pl0b_own_62_loop[], pl0b_own_63[], pl0b_own_63_loop[],
	pl0b_own_64[], pl0b_own_64_loop[], pl0b_own_65[], pl0b_own_65_loop[], pl0b_own_66[], pl0b_own_25[],
	pl0b_own_25_loop[], pl0b_own_26[], pl0b_own_26_loop[], pl0b_own_27[], pl0b_own_27_loop[], pl0b_own_21[],
	pl0b_own_21_loop[], pl0b_own_22[], pl0b_own_22_loop[], pl0b_own_23[], pl0b_own_23_loop[], pl0b_own_85[],
	pl0b_own_85_loop[], pl0b_own_86[], pl0b_own_86_loop[], pl0b_own_87[], pl0b_own_87_loop[], pl0b_own_81[],
	pl0b_own_81_loop[], pl0b_own_24[], pl0b_own_24_loop[], pl0b_own_28[], pl0b_own_28_loop[], pl0b_own_29[],
	pl0b_own_29_loop[], pl0b_own_30[], pl0b_own_30_loop[], pl0b_own_31[], pl0b_own_31_loop[], pl0b_own_32[],
	pl0b_own_32_loop[], pl0b_own_33[], pl0b_own_33_loop[], pl0b_own_34[], pl0b_own_34_loop[], pl0b_own_35[],
	pl0b_own_35_loop[], pl0b_own_69[], pl0b_unused_02[], pl0b_own_70[], pl0b_unused_03[], pl0b_own_71[],
	pl0b_unused_04[], pl0b_own_09[], pl0b_own_09_loop[], pl0b_own_36[], pl0b_own_43[], pl0b_own_37[],
	pl0b_own_44[], pl0b_own_38[], pl0b_own_45[], pl0b_own_40[], pl0b_own_40_loop[], pl0b_own_41[],
	pl0b_own_41_loop[], pl0b_own_42[], pl0b_own_42_loop[], pl0b_own_39[], pl0b_own_39_loop[], pl0b_own_47[],
	pl0b_own_48[], pl0b_own_49[], pl0b_own_49_loop[], pl0b_own_51[], pl0b_shot_00[], pl0b_shot_00_loop[],
	pl0b_shot_01[], pl0b_shot_01_loop[], pl0b_shot_02[], pl0b_shot_02_loop[], pl0b_shot_15[], pl0b_shot_16[],
	pl0b_shot_17[], pl0b_shot_06[], pl0b_shot_21[], pl0b_shot_03[], pl0b_unused_05[], pl0b_shot_18[],
	pl0b_shot_18_loop[], pl0b_ef_00[], pl0b_ef_02[], pl0b_ef_03[], pl0b_ef_04[], pl0b_ef_05[], pl0b_ef_06[],
	pl0b_ef_07[], pl0b_ef_08[], pl0b_ef_09[], pl0b_ef_10[], pl0b_ef_11[], pl0b_ef_12[], pl0b_ef_13[],
	pl0b_ef_14[], pl0b_ef_15[], pl0b_ef_16[], pl0b_ef_17[], pl0b_ef_18[];
extern const Sint32 *const pl0b_unk_04[], *const pl0b_nml_tbl[], *const pl0b_atck_tbl[], *const pl0b_own_tbl[],
	*const pl0b_dm_tbl[], *const pl0b_ef_tbl[], *const pl0b_shot_tbl[];
extern const Sint32 *const *const pl0b_grp_tbl[];
extern const void *const pl0b_char_head[];

const void *const pl0b_char_head[] = {
	pl0b_grp_tbl, pl0b_unk_04, pl0b_shot_tbl, pl0b_ef_tbl,
};

const Sint32 *const pl0b_unk_04[] = {
	pl0b_own_02, pl0b_own_03, pl0b_own_04, pl0b_own_05, pl0b_own_06, pl0b_own_07,
	pl0b_own_08, 0,
};

const Sint32 *const *const pl0b_grp_tbl[] = {
	pl0b_nml_tbl, pl0b_dm_tbl, pl0b_own_tbl, pl0b_atck_tbl, pl0b_nml_tbl, pl0b_dm_tbl,
	pl0b_own_tbl, pl0b_atck_tbl, pl0b_nml_tbl, pl0b_dm_tbl, pl0b_own_tbl, pl0b_atck_tbl,
};

const Sint32 *const pl0b_nml_tbl[] = {
	pl0b_nml_00, pl0b_nml_01, pl0b_nml_02, pl0b_nml_03, pl0b_nml_04, pl0b_nml_05,
	pl0b_nml_06, pl0b_nml_07, pl0b_nml_08, pl0b_nml_09, pl0b_nml_10, pl0b_nml_11,
	pl0b_nml_12, pl0b_nml_13, pl0b_nml_14, pl0b_nml_15, pl0b_nml_16, pl0b_nml_17,
	pl0b_nml_18, pl0b_nml_19, pl0b_nml_20, pl0b_nml_21, pl0b_nml_22, pl0b_nml_23,
	pl0b_nml_24, pl0b_nml_25, pl0b_nml_26, pl0b_nml_27, pl0b_nml_28, pl0b_nml_29,
	pl0b_nml_30, pl0b_nml_31, pl0b_nml_32, pl0b_nml_33, pl0b_nml_34, pl0b_nml_35,
	pl0b_nml_36, pl0b_nml_37, pl0b_nml_38, pl0b_nml_39, pl0b_nml_40, pl0b_nml_02,
	pl0b_nml_42, pl0b_nml_42, pl0b_nml_44, pl0b_nml_45, pl0b_nml_46, pl0b_nml_47,
	pl0b_nml_48, pl0b_nml_49, pl0b_nml_00, pl0b_nml_51, pl0b_nml_52, pl0b_nml_52,
	pl0b_nml_54, pl0b_nml_55, pl0b_nml_56, pl0b_nml_56, pl0b_nml_55, pl0b_nml_55,
	pl0b_nml_00, pl0b_nml_61, pl0b_nml_62, pl0b_nml_00, pl0b_nml_64, pl0b_nml_65,
	pl0b_nml_66, pl0b_nml_67, pl0b_nml_68, pl0b_nml_69, pl0b_nml_70, pl0b_nml_71,
	pl0b_nml_72, pl0b_nml_00, pl0b_nml_00, pl0b_nml_00, pl0b_nml_00, pl0b_nml_00,
	pl0b_nml_00, pl0b_nml_00, pl0b_nml_80, pl0b_nml_81, pl0b_nml_82, pl0b_nml_83,
	pl0b_nml_84, pl0b_nml_85, pl0b_nml_86, pl0b_nml_87, pl0b_nml_88, pl0b_nml_89,
	0,
};

const Sint32 *const pl0b_atck_tbl[] = {
	pl0b_atck_00, pl0b_atck_00, pl0b_atck_02, pl0b_atck_03, pl0b_atck_04, pl0b_atck_05,
	pl0b_atck_06, pl0b_atck_06, pl0b_atck_08, pl0b_atck_08, pl0b_atck_10, pl0b_atck_11,
	pl0b_atck_12, pl0b_atck_13, pl0b_atck_14, pl0b_atck_15, pl0b_atck_16, pl0b_atck_17,
	pl0b_atck_18, pl0b_atck_19, pl0b_atck_20, pl0b_atck_21, pl0b_atck_22, pl0b_atck_23,
	pl0b_atck_18, pl0b_atck_19, pl0b_atck_20, pl0b_atck_21, pl0b_atck_22, pl0b_atck_23,
	pl0b_atck_30, 0,
};

const Sint32 *const pl0b_own_tbl[] = {
	pl0b_own_00, pl0b_own_01, pl0b_own_02, pl0b_own_03, pl0b_own_04, pl0b_own_05,
	pl0b_own_06, pl0b_own_07, pl0b_own_08, pl0b_own_09, pl0b_own_10, pl0b_own_11,
	pl0b_own_12, pl0b_own_01, pl0b_own_14, pl0b_own_15, pl0b_own_16, pl0b_own_17,
	pl0b_own_18, pl0b_own_19, pl0b_own_20, pl0b_own_21, pl0b_own_22, pl0b_own_23,
	pl0b_own_24, pl0b_own_25, pl0b_own_26, pl0b_own_27, pl0b_own_28, pl0b_own_29,
	pl0b_own_30, pl0b_own_31, pl0b_own_32, pl0b_own_33, pl0b_own_34, pl0b_own_35,
	pl0b_own_36, pl0b_own_37, pl0b_own_38, pl0b_own_39, pl0b_own_40, pl0b_own_41,
	pl0b_own_42, pl0b_own_43, pl0b_own_44, pl0b_own_45, pl0b_own_46, pl0b_own_47,
	pl0b_own_48, pl0b_own_49, pl0b_own_49, pl0b_own_51, pl0b_own_51, pl0b_own_53,
	pl0b_own_53, pl0b_nml_00, pl0b_nml_00, pl0b_own_57, pl0b_own_58, pl0b_own_58,
	pl0b_own_60, pl0b_own_61, pl0b_own_62, pl0b_own_63, pl0b_own_64, pl0b_own_65,
	pl0b_own_66, pl0b_own_66, pl0b_own_66, pl0b_own_69, pl0b_own_70, pl0b_own_71,
	pl0b_nml_00, pl0b_nml_00, pl0b_own_74, pl0b_own_75, pl0b_own_76, pl0b_own_77,
	pl0b_own_78, pl0b_own_79, pl0b_own_80, pl0b_own_81, pl0b_own_82, pl0b_own_83,
	pl0b_own_84, pl0b_own_85, pl0b_own_86, pl0b_own_87, 0,
};

const Sint32 *const pl0b_dm_tbl[] = {
	pl0b_dm_00, pl0b_dm_01, pl0b_dm_02, pl0b_dm_03, pl0b_dm_04, pl0b_dm_05,
	pl0b_dm_06, pl0b_dm_07, pl0b_dm_08, pl0b_dm_09, pl0b_nml_21, pl0b_nml_22,
	pl0b_nml_23, pl0b_nml_24, pl0b_nml_25, pl0b_nml_26, pl0b_nml_27, pl0b_nml_28,
	pl0b_nml_29, pl0b_dm_19, pl0b_dm_20, pl0b_dm_21, pl0b_dm_22, pl0b_dm_23,
	pl0b_dm_24, pl0b_dm_25, pl0b_dm_26, pl0b_dm_27, pl0b_dm_19, pl0b_dm_21,
	pl0b_nml_30, pl0b_nml_31, pl0b_dm_32, pl0b_dm_33, pl0b_dm_34, pl0b_dm_35,
	pl0b_dm_36, pl0b_dm_37, pl0b_dm_37, pl0b_dm_39, pl0b_dm_39, pl0b_dm_41,
	pl0b_dm_42, pl0b_nml_52, pl0b_dm_44, pl0b_dm_45, pl0b_dm_46, pl0b_dm_47,
	pl0b_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl0b_win0, pl0b_appear1, pl0b_appear10, pl0b_appear14, pl0b_appear20, pl0b_appear23, pl_init,
   pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set
   (63 + no) */
const Sint32 pl0b_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0b_nml_01[] = {
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_NEXT( pl0b_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0b_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl0b_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0b_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0b_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   208,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0b_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0b_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   258,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   259,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0b_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_16_loop ),
};

/* nml 17: pl0b_sp81, pl0b_sp82, pl0b_spc2, pl0b_spe9, pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22,
   pl_land_set */
const Sint32 pl0b_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl0b_nml_18[] = {
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   228,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   229,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   232,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl0b_spb1, pl0b_spe2, pl_to_ochi */
const Sint32 pl0b_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   234,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0b_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   238,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   241,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   244,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0b_nml_20[] = {
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   247,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_20_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl0b_nml_62[] = {
	CG_FRAME(     4,          0,    0,    1,   773,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   774,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   775,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   209,     -1, 103,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0b_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl0b_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl0b_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   279,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   281,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   282,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   284,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl0b_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287, 0x1436,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0b_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    2,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl0b_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0b_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0b_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0b_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0b_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0b_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   271,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0b_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   271,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl0b_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   435,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   436,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0b_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   436,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   435,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_29_loop ),
};

const Sint32 pl0b_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   465,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   466,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   465,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   468,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   467,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl0b_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   275,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1, 102,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl0b_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   321,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   320,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   318,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_31 ),
};

/* nml 36: pl0b_appear0 */
const Sint32 pl0b_nml_36[] = {
	CG_FRAME(     8,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_80[] = {
	CG_FRAME(     1,          0,    0,    1,   351,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   351,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_80_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   353,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_80_loop ),
};

const Sint32 pl0b_nml_81[] = {
	CG_FRAME(    12,          0,    0,    0,   354,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   356,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_81_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_81_loop ),
};

const Sint32 pl0b_nml_82[] = {
	CG_FRAME(     8,          0,    0,    0,   430,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   430,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   430,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   430,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   433,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_82 ),
};

const Sint32 pl0b_nml_83[] = {
	CG_FRAME(     8,          0,    0,    0,   434,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   200,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 84: pl0b_appear11, pl0b_appear21 */
const Sint32 pl0b_nml_84[] = {
	CG_FRAME(     8,          0,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   441,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   441,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   441,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   442,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   443,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_84 ),
};

/* nml 85: pl0b_appear13 */
const Sint32 pl0b_nml_85[] = {
	CG_FRAME(     8,          0,    0,    0,   444,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   445,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   446,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_86[] = {
	CG_FRAME(     8,          0,    0,    0,   448,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   449,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   450,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   451, 0xf002,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   452,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   453,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   454,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    0,   455,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_87[] = {
	CG_FRAME(     8,          0,    0,    0,   456, 0xf003,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   457,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   458,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   459,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   460,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   461,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   462,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   205,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 44: win_0000, win_1000 (44 + win_pause_no), win_2000 (44 + win_pause_no) */
const Sint32 pl0b_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   365, 0x3013,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365, 0x1440,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_44_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   366,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   367,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   368,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_44_loop ),
};

/* nml 88: win_0000 */
const Sint32 pl0b_nml_88[] = {
	CG_FRAME(     6,          0,    0,    0,   366,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   367,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_88_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   368,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_88_loop ),
};

/* nml 89: win_0000 */
const Sint32 pl0b_nml_89[] = {
	CG_FRAME(     6,          0,    0,    0,   369,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   367,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_89_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   368,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_89_loop ),
};

const Sint32 pl0b_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_45_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   394,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   395,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   397,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   399,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   400,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   406,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   409,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_45_loop ),
};

const Sint32 pl0b_nml_46[] = {
	CG_FRAME(     3,          0,    0,    0,   483,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   484, 0x3008,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x1023,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   485,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   488,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489, 0x3009,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489, 0x1025,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   370,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   373,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   376,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   378,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379, 0x1022,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379, 0x3021,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_46_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_46_loop ),
};

const Sint32 pl0b_nml_47[] = {
	CG_FRAME(     3,          0,    0,    0,   483,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   484, 0x1022,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x3008,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   485,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   488,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   489, 0x1022,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489, 0x3009,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   490,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   494,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   357,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   358,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   359,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360, 0x1022,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360, 0x3021,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_47_loop ),
};

const Sint32 pl0b_nml_48[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   411,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   412,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   413,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   414,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   415,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   416,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   417,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422, 0x3012,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   423,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_48_loop ),
};

const Sint32 pl0b_nml_49[] = {
	CG_FRAME(     8,          0,    0,    0,   424,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   425,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_49_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   426,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   427,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   428,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   429,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_49_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0b_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   338,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   339,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   340, 0x1433,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   341,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   342,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   344,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_42_loop ),
};

const Sint32 pl0b_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   200,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0b_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0b_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

const Sint32 pl0b_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   726,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   727,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   728,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   729,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   730,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   734,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   760,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   761,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   762,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   763,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   745,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   746,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   747,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   749,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   750,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   751,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   752,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   753,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   754,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   755,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   741,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   742,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   743,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   739,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   740,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_00 ),
};

const Sint32 pl0b_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   727,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_01_loop ),
};

const Sint32 pl0b_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   727,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   728,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   727,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl0b_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   728,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   729,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   728,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   727,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   726,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_03_loop ),
};

const Sint32 pl0b_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   730,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   730,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_04_loop ),
};

const Sint32 pl0b_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   731,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   732,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   730,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0b_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   732,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   733,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   732,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   731,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   730,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_06_loop ),
};

const Sint32 pl0b_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   735,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   735,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_07_loop ),
};

const Sint32 pl0b_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   737,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   735,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_08_loop ),
};

const Sint32 pl0b_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   737,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   738,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   737,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   735,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_09_loop ),
};

const Sint32 pl0b_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   732,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl0b_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   746,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl0b_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   747,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl0b_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0b_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   750,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0b_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   751,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0b_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   752,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   753,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   754,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0b_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   755,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl0b_dm_27 ),
};

const Sint32 pl0b_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   734,     -1,   4,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   734,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_32_loop ),
};

const Sint32 pl0b_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   732,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   762,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   762,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl0b_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   748,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl0b_dm_33_loop ),
};

/* nml 61: pl_escape_set */
const Sint32 pl0b_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   469,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   470,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   471,     -1, 101,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl0b_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   266,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   271,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   328,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl0b_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   327,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   328,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl0b_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   436,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   777,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   776,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_23[] = {
	CG_FRAME(     4,          0,    0,    0,   742,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   741,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   743,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   744,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_23_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl0b_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   745,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl0b_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   746,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl0b_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   747,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl0b_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   748,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl0b_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   749,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl0b_dm_42 ),
};

const Sint32 pl0b_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   739,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   740,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_27 ),
};

const Sint32 pl0b_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   746,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   252,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   253,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0b_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   758,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   759,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0b_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   260,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0b_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   764,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   765,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   753, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   752,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   753,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   754,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   755,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0b_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   764,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   765,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   766, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   770,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   771,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   772,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   753, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   752,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   753,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   754,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   755,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_48_loop ),
};

const Sint32 pl0b_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   472, 0x1120,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   473,     -1,  27,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   474,     -1,  27,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   475,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   475,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_00_loop ),
};

const Sint32 pl0b_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   567, 0x1221,  78,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,  79,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   567,     -1,  78,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_02_loop ),
};

const Sint32 pl0b_atck_03[] = {
	CG_FRAME(     3,          4,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   602,     -1,  28,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_03_loop ),
};

const Sint32 pl0b_atck_04[] = {
	CG_FRAME(     1,          0,    0,    1,   476,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x1322,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  30,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  31,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  32,  133,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   482,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_04_loop ),
};

const Sint32 pl0b_atck_05[] = {
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601, 0x1322,  80,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   501,     -1,  81,   14,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   502,     -1,  81,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   503,     -1,  81,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   603,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   604,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_05_loop ),
};

const Sint32 pl0b_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   484, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,  33,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_06_loop ),
};

const Sint32 pl0b_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   577,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   571,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   572, 0x1224,  83,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   573,     -1,  84,  107,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   574,     -1,  84,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   575,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_08_loop ),
};

const Sint32 pl0b_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   488,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489, 0x1325,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  36,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   490,     -1,  36,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   492,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_10_loop ),
};

const Sint32 pl0b_atck_11[] = {
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  39,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1,  39,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_11_loop ),
};

const Sint32 pl0b_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   516, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   517,     -1,  41,   16,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   518,     -1,  41,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   519,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   209,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_12_loop ),
};

const Sint32 pl0b_atck_13[] = {
	CG_FRAME(     1,          0,    0,    0,   578,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   579,     -1,  42,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   580, 0x1221,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  44,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   582,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   583,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   584,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_13_loop ),
};

const Sint32 pl0b_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   520, 0x1322,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   521,     -1,  85,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  47,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523,     -1,  47,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   524,     -1,  47,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   525,     -1,  47,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   521,     -1,  85,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   584,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_14_loop ),
};

const Sint32 pl0b_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   526, 0x1123,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   527,     -1,  49,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   526,     -1,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   259,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   209,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_15_loop ),
};

const Sint32 pl0b_atck_16[] = {
	CG_FRAME(     4,       0x0a,    0,    0,   585, 0x1224,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,  52,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   588,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   585,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_16_loop ),
};

const Sint32 pl0b_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   528,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   529, 0x1325,  54,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,  55,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   532,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   533,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   534,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_17_loop ),
};

const Sint32 pl0b_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   535, 0x1120,  86,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  56,   24,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  56,   24,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  56,   24,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  56,   24,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  56,   24,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  56,   24,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   535,     -1,  56,    0,   3,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   591, 0x1221,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592,     -1,  57,   25,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   593,     -1,  57,   25,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594,     -1,  57,   25,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595,     -1,  57,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,  86,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,  86,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   539,     -1,  86,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540, 0x1322,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  58,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  58,   27,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   543,     -1,  58,   27,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   542,     -1,  58,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   544,     -1,  58,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   546, 0x1123,  86,    0,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547,     -1,  59,   28,   4,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  59,   28,   0,    44,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  59,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,   596,     -1,  86,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597, 0x1224,  60,   30,   0,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   598,     -1,  60,   30,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   599,     -1,  60,   30,   0,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   600,     -1,  60,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   596,     -1,  86,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   231,     -1,  86,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   555,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   550,     -1,  61,    0,   0,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   551, 0x1325,  61,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,  62,   32,   4,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   553,     -1,  62,   32,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   554,     -1,  62,    0,   3,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   555,     -1,  86,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,  86,    0,   3,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   233,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   234,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl0b_nml_71[] = {
	CG_FRAME(     1,          0,    0,    1,   476,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x1322,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  30,  140,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  31,  141,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  32,  142,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   482,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl0b_nml_72[] = {
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511, 0x1325,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  39,  143,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1,  39,  143,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0b_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl0b_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0b_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   297,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   298,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   300,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  87,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_51 ),
};

/* own 2: pl0b_nage00 */
const Sint32 pl0b_own_02[] = {
	CG_FRAME(    15,          0,    1,    0,   696,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   697,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   698,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   699,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   700,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
};

const Sint32 pl0b_own_02_loop[] = {
	CG_FRAME(     8,          0,    1,    0,   701,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    1,   702, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   701,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   702,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   703,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    1,    0,   700,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_NEXT( pl0b_own_02_loop ),
};

/* own 3: pl0b_nage01 */
const Sint32 pl0b_own_03[] = {
	CG_FRAME(     7,          0,    1,    0,   702,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   703,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   704,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   705,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   706,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
};

const Sint32 pl0b_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   706,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_NEXT( pl0b_own_03_loop ),
};

/* own 4: pl0b_nage02 */
const Sint32 pl0b_own_04[] = {
	CG_FRAME(     8,          0,    0,    0,   707,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   708, 0x3011,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   708,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   707,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_04_loop ),
};

/* own 5: pl0b_nage04 */
const Sint32 pl0b_own_05[] = {
	CG_FRAME(     8,          0,    0,    0,   709,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   710,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   711,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   711,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_05_loop ),
};

/* own 6: pl0b_nage10 */
const Sint32 pl0b_own_06[] = {
	CG_FRAME(     3,          0,    1,    0,   712,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   713,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   714,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   715,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   716,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   716, 0x300d,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   716,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
};

const Sint32 pl0b_own_06_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   717,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   716,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_06_loop ),
};

/* own 7: pl0b_nage12 */
const Sint32 pl0b_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   718,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   721,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_07_loop ),
};

/* own 8: pl0b_nage13 */
const Sint32 pl0b_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,   722,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   723,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   724,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_08_loop ),
};

const Sint32 pl0b_atck_30[] = {
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   558,     -1,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   559, 0x1224,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   560,     -1,  64,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   561,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   562,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_30_loop ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl0b_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   362,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   362,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl0b_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   537,     -1,  11,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   537,     -1,  11,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   537,     -1,  11,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl0b_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   359,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   362,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl0b_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* own 0: pl0b_spd0 */
const Sint32 pl0b_own_00[] = {
	CG_FRAME(     1,          0,    0,   -1,   606, 0x143a,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   607, 0x301a,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   608,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   609, 0x1022,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,  138,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   611,     -1,  90,  139,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_00_loop ),
};

/* own 10: pl0b_sp10 (10 + atck_level) */
const Sint32 pl0b_own_10[] = {
	CG_FRAME(     1,          0,    0,   -1,   606, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   607, 0x301a,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   608,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   609, 0x1022,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   44,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   611,     -1,  90,   45,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_10_loop ),
};

const Sint32 pl0b_own_11[] = {
	CG_FRAME(     2,          0,    0,   -1,   606, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   606, 0x301a,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   608, 0x1022,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  94,   46,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   610,     -1,  89,   47,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   611,     -1,  90,   48,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   611,     -1,  90,   49,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_11_loop ),
};

const Sint32 pl0b_own_12[] = {
	CG_FRAME(     2,          0,    0,   -1,   606, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   606, 0x301a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   608,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609, 0x1022,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  94,   50,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  94,   51,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   611, 0x1022,  90,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   611,     -1,  90,   55,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_12_loop ),
};

/* own 1: pl0b_spd2; own 13: pl0b_sp12 */
const Sint32 pl0b_own_01[] = {
	CG_FRAME(     8,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_01_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_01_loop ),
};

/* own 74: pl0b_sp90 (74 + atck_level) */
const Sint32 pl0b_own_74[] = {
	CG_FRAME(     1,          0,    0,   -1,   651, 0x143c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   652, 0x300b,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   653,     -1,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   654, 0x1022,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   655,     -1,  96,  123,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,  97,  124,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   660,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_74_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_74_loop ),
};

const Sint32 pl0b_own_75[] = {
	CG_FRAME(     2,          0,    0,   -1,   651, 0x143c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   665, 0x300b,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   666,     -1,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   667,     -1,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   668,     -1,  95,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   669,     -1, 100,  125,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   670,     -1, 100,  125,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   652,     -1, 100,  126,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   654,     -1,  96,  127,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655,     -1,  96,  128,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   656, 0x1022,  97,  129,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,  97,  130,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   660,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,  97,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_75_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_75_loop ),
};

/* own 14: pl0b_sp00, pl0b_spa0 */
const Sint32 pl0b_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_15[] = {
	CG_FRAME(     5,          0,    0,    1,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_15 ),
};

const Sint32 pl0b_own_16[] = {
	CG_FRAME(     5,          0,    0,    1,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    1,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_NEXT( pl0b_own_16 ),
};

const Sint32 pl0b_own_17[] = {
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    0,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    2,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    9,     0 ),
	CG_NEXT( pl0b_own_17 ),
};

/* own 18: pl0b_sp01 (18 + atck_level) */
const Sint32 pl0b_own_18[] = {
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3018,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_18_loop ),
};

const Sint32 pl0b_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3018,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_19_loop ),
};

const Sint32 pl0b_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x3018,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_20_loop ),
};

const Sint32 pl0b_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    1,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_53_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_53_loop ),
};

/* own 82: pl0b_sp80 (82 + atck_level), pl0b_spc0 (82 + atck_level) */
const Sint32 pl0b_own_82[] = {
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  86,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683, 0x3009,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684, 0x1025,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_82_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   685,     -1,  62,  117,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   686,     -1,  62,  117,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_82_loop ),
};

const Sint32 pl0b_own_83[] = {
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  86,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683, 0x3009,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684, 0x1025,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_83_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   685,     -1,  62,  134,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   686,     -1,  62,  134,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_83_loop ),
};

const Sint32 pl0b_own_84[] = {
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  86,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683, 0x3009,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684, 0x1025,  61,    0,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_84_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   685,     -1,  62,  118,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   686,     -1,  62,  118,   0,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_84_loop ),
};

/* own 76: pl0b_sp81 */
const Sint32 pl0b_own_76[] = {
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   249,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_76_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   253,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_76_loop ),
};

/* own 77: pl0b_spc1 */
const Sint32 pl0b_own_77[] = {
	CG_FRAME(     1,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   259,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   209,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 78: pl0b_spc1 */
const Sint32 pl0b_own_78[] = {
	CG_FRAME(     1,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   259,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   259,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_57[] = {
	CG_FRAME(     2,          0,    0,   -1,   606, 0x301a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   607,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   608,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   609,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   44,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   611, 0x1022,  90,   45,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_57_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_57_loop ),
};

const Sint32 pl0b_own_58[] = {
	CG_FRAME(     2,          0,    0,   -1,   606, 0x301a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   607,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   608,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  88,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  94,   50,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   609,     -1,  94,   51,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   610,     -1,  89,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   611, 0x1022,  90,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,  90,   55,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,  91,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   616,     -1,  92,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_58_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_58_loop ),
};

const Sint32 pl0b_own_79[] = {
	CG_FRAME(     1,          0,    0,    0,   618,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_79_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    1,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_79_loop ),
};

const Sint32 pl0b_own_80[] = {
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_80_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   619,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   620,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   621,     -1,  93,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_80_loop ),
};

/* own 60: pl0b_spa1 (60 + atck_level) */
const Sint32 pl0b_own_60[] = {
	CG_FRAME(     1,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x300a,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_60_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_60_loop ),
};

const Sint32 pl0b_own_61[] = {
	CG_FRAME(     4,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x300a,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_61_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_61_loop ),
};

const Sint32 pl0b_own_62[] = {
	CG_FRAME(     7,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   623, 0x300a,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_62_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   625,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_62_loop ),
};

/* own 63: pl0b_spa3 (63 + atck_level) */
const Sint32 pl0b_own_63[] = {
	CG_FRAME(     5,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_63_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_63_loop ),
};

const Sint32 pl0b_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_64_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_64_loop ),
};

const Sint32 pl0b_own_65[] = {
	CG_FRAME(     3,          0,    0,    0,   626,     -1,  67,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_65_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_65_loop ),
};

/* own 66: pl0b_spb0 (66 + atck_level) */
const Sint32 pl0b_own_66[] = {
	CG_FRAME(     3,          0,    0,    0,   675,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   676,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   677, 0x1025,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   678, 0x300c, 104,  119,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   679,     -1, 104,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   680,     -1, 104,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   681,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   263,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   264,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    2,   264,     -1,  16,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_25_loop ),
};

const Sint32 pl0b_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   695,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   609,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,   1,   65,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   611,     -1,   1,   66,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   611,     -1,   1,   67,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_26_loop ),
};

const Sint32 pl0b_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   529,     -1,  54,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,  55,   68,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   531,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   532,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   533,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   534,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_27_loop ),
};

const Sint32 pl0b_own_21[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   56,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_21_loop ),
};

const Sint32 pl0b_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1022,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   57,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1022,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   59,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_22_loop ),
};

const Sint32 pl0b_own_23[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1022,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   60,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1022,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   62,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1022,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,   64,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_23_loop ),
};

/* own 85: pl0b_sp20 (85 + atck_level) */
const Sint32 pl0b_own_85[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  113,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_85_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,  113,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_85_loop ),
};

const Sint32 pl0b_own_86[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  114,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  115,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_86_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,  115,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_86_loop ),
};

const Sint32 pl0b_own_87[] = {
	CG_FRAME(     2,          0,    0,    0,   207, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   630,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  135,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  136,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  137,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_87_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  69,  137,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_87_loop ),
};

const Sint32 pl0b_own_81[] = {
	CG_FRAME(     6,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_81_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_81_loop ),
};

/* own 24: pl0b_sp22 */
const Sint32 pl0b_own_24[] = {
	CG_FRAME(     5,          0,    0,    0,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_24_loop ),
};

/* own 28: pl0b_sp50 */
const Sint32 pl0b_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   618, 0x301e,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   619,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   621,     -1,  16,    0,   1,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_NEXT( pl0b_own_28_loop ),
};

/* own 29: pl0b_sp52 */
const Sint32 pl0b_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   622,     -1,  72,    0,   1,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    1,   623, 0x301f,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624, 0x3029,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   624,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   625,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,  71,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   605,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_29_loop ),
};

/* own 30: pl0b_sp60 (30 + atck_level) */
const Sint32 pl0b_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   606, 0x3020,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   607, 0x143c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   608,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610, 0x143c,   1,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610, 0x1022,   1,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   617,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   695,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   609, 0x3021,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   610, 0x1022,   1,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   610, 0x143c,   1,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   611,     -1,   1,   72,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_30_loop ),
};

const Sint32 pl0b_own_31[] = {
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   606, 0x3020,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607, 0x143c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,   1,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610, 0x1022,   1,   74,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610, 0x143c,   1,   74,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,   75,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   617,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   695,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   609, 0x3021,   1,   76,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   610, 0x1022,   1,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   611,     -1,   1,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_31_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_31_loop ),
};

const Sint32 pl0b_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   606, 0x3020,  16,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607, 0x143c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   608,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609, 0x143c,   1,  131,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   610, 0x1022,   1,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,   80,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   617,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   695,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   609, 0x143c,   1,  132,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   610, 0x1022,   1,   81,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,   82,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   617,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   695,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   609, 0x3021,   1,   83,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   610, 0x1022,   1,   84,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   611,     -1,   1,   85,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   616,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_32_loop ),
};

/* own 33: pl0b_sp70 (33 + atck_level) */
const Sint32 pl0b_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   86,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510, 0x301d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   511,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512, 0x1025,  39,   90,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   515,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_33_loop ),
};

const Sint32 pl0b_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   91,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   92,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510, 0x301d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   511,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512, 0x1025,  39,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_34_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_34_loop ),
};

const Sint32 pl0b_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   97,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1022,  73,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510, 0x301d,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   511,     -1,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512, 0x1025,  39,  103,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_35_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_35_loop ),
};

const Sint32 pl0b_own_69[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   86,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690, 0x300f,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   88,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   89,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   489, 0x1025,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   489, 0x301d,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  36,  112,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   491,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_10_loop ),
};

const Sint32 pl0b_unused_02[] = {	/* nothing reaches it */
	0x00007660,
};

const Sint32 pl0b_own_70[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   91,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690, 0x300f,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   92,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   95,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   489, 0x301d,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   489, 0x1025,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  36,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   491,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_10_loop ),
};

const Sint32 pl0b_unused_03[] = {	/* nothing reaches it */
	0x00007924,
};

const Sint32 pl0b_own_71[] = {
	CG_FRAME(     4,          0,    0,    0,   627, 0x301c,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   628,     -1,  25,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   629,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   630,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   687,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   97,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690, 0x300f,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  74,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   688,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   689, 0x1025,  73,  102,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   687,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   489, 0x301d,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   489, 0x1025,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,  36,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   491,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_10_loop ),
};

const Sint32 pl0b_unused_04[] = {	/* nothing reaches it */
	0x00007c38,
};

/* own 9: pl0b_sp30 */
const Sint32 pl0b_own_09[] = {
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331, 0x3010,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_09_loop ),
};

/* own 36: pl0b_spe0 */
const Sint32 pl0b_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   207, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_43[] = {
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  86,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540, 0x1022,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541, 0x3008,  58,  104,   4,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  58,  104,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  58,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  86,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  86,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

const Sint32 pl0b_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_44[] = {
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  86,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540, 0x1022,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541, 0x300a,  58,  105,   4,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  58,  105,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  58,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  86,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  86,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

const Sint32 pl0b_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   207,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_45[] = {
	CG_FRAME(     1,          0,    0,    1,   539,     -1,  86,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   540, 0x1022,  86,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541, 0x300b,  58,  106,   4,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,  58,  106,   0,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  58,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  86,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  86,    0,   3,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   232,     -1,  86,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

/* own 40: pl0b_spe_land_set */
const Sint32 pl0b_own_40[] = {
	CG_FRAME(     6,          0,    0,    1,   351, 0x144b,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   352, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_40_loop ),
};

const Sint32 pl0b_own_41[] = {
	CG_FRAME(    14,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_41_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_41_loop ),
};

/* own 42: pl0b_spe6 */
const Sint32 pl0b_own_42[] = {
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_42_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_42_loop ),
};

/* own 39: pl0b_spe_land_set */
const Sint32 pl0b_own_39[] = {
	CG_FRAME(     8,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_39_loop ),
};

/* own 47: pl0b_sp40 */
const Sint32 pl0b_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   630, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  110,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   635,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   633,     -1,  69,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   634,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   631,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* own 48: pl0b_sp41 */
const Sint32 pl0b_own_48[] = {
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   637,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_49_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   638, 0x1025,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   639,     -1,  69,  110,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   640,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   641,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_49_loop ),
};

const Sint32 pl0b_own_51[] = {
	CG_FRAME(     3,          0,    0,    0,   638,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   639,     -1,  70,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   642,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 *const pl0b_ef_tbl[] = {
	pl0b_ef_00, pl0b_ef_00, pl0b_ef_02, pl0b_ef_03, pl0b_ef_04, pl0b_ef_05,
	pl0b_ef_06, pl0b_ef_07, pl0b_ef_08, pl0b_ef_09, pl0b_ef_10, pl0b_ef_11,
	pl0b_ef_12, pl0b_ef_13, pl0b_ef_14, pl0b_ef_15, pl0b_ef_16, pl0b_ef_17,
	pl0b_ef_18, 0,
};

const Sint32 *const pl0b_shot_tbl[] = {
	pl0b_shot_00, pl0b_shot_01, pl0b_shot_02, pl0b_shot_03, pl0b_shot_03, pl0b_shot_03,
	pl0b_shot_06, pl0b_shot_06, pl0b_shot_06, pl0b_shot_06, pl0b_shot_06, pl0b_shot_06,
	pl0b_shot_00, pl0b_shot_01, pl0b_shot_02, pl0b_shot_15, pl0b_shot_16, pl0b_shot_17,
	pl0b_shot_18, pl0b_shot_18, pl0b_shot_18, pl0b_shot_21, pl0b_shot_21, pl0b_shot_21,
	0,
};

const Sint32 pl0b_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_00_loop ),
};

const Sint32 pl0b_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_01_loop ),
};

const Sint32 pl0b_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_02_loop ),
};

const Sint32 pl0b_shot_15[] = {
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   5,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   5,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   5,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   196,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   198,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_16[] = {
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   5,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   5,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   5,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   5,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   5,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   5,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   196,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   198,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_17[] = {
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   5,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   5,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   5,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   5,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   5,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   5,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   196,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   198,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,   162,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   164,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   166,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_21[] = {
	CG_FRAME(     1,          0,    0,    0,   168,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   169,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   170,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   172,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   173,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   179,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_03[] = {
	CG_FRAME(     1,          0,    0,    3,   132,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   133,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   134,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   135,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   136,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   137,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   138,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   139,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   140,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   141,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   132,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   133,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   134,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   135,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   136,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   137,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   142,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   143,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   144,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   145,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   146,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   147,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   148,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   149,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   150,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   151,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   142,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   143,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   144,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   145,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   146,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   147,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   152,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   153,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   154,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   155,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   156,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   157,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   158,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   159,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   160,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   161,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   152,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   153,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   154,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   155,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   156,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   157,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_unused_05[] = {	/* nothing reaches it */
	0x00008fd8,
};

const Sint32 pl0b_shot_18[] = {
	CG_FRAME(    16,          0,    0,    3,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_18_loop ),
};

const Sint32 pl0b_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    66,     -1 ),
};

const Sint32 pl0b_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    67,     -1 ),
};

const Sint32 pl0b_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    68,     -1 ),
};

const Sint32 pl0b_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl0b_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl0b_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl0b_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl0b_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1 ),
};

const Sint32 pl0b_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl0b_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1 ),
};

const Sint32 pl0b_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl0b_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    77,     -1 ),
};

const Sint32 pl0b_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   120,     -1 ),
};

const Sint32 pl0b_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   121,     -1 ),
};

const Sint32 pl0b_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1 ),
};

const Sint32 pl0b_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   123,     -1 ),
};

const Sint32 pl0b_ef_17[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   387,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   388,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   389,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   382,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   383,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   384,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   385,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   386,     -1 ),
	CG_NEXT( pl0b_ef_17 ),
};

const Sint32 pl0b_ef_18[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   390,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   391,     -1 ),
};

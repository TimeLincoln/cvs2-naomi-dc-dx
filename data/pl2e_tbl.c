/* God Rugal (a boss) (fighter 46): the animations, PL2E_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl2e_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl2e_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl2e.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl2e_GROUP_tbl     a group's animations
   pl2e_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl2e_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl2e_shot_NN, pl2e_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl2e_unused_NN     frames that nothing reaches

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

extern const Sint32 pl2e_nml_00[], pl2e_nml_00_loop[], pl2e_nml_01[], pl2e_nml_02[], pl2e_nml_03[],
	pl2e_nml_04[], pl2e_nml_05[], pl2e_nml_06[], pl2e_nml_06_loop[], pl2e_nml_07[], pl2e_nml_08[],
	pl2e_nml_09[], pl2e_nml_09_loop[], pl2e_nml_10[], pl2e_nml_11[], pl2e_nml_12[], pl2e_nml_12_loop[],
	pl2e_nml_13[], pl2e_nml_14[], pl2e_nml_15[], pl2e_nml_15_loop[], pl2e_nml_16[], pl2e_nml_16_loop[],
	pl2e_nml_17[], pl2e_nml_17_loop[], pl2e_own_33[], pl2e_own_33_loop[], pl2e_nml_18[], pl2e_nml_51[],
	pl2e_nml_19[], pl2e_nml_19_loop[], pl2e_nml_62[], pl2e_nml_62_loop[], pl2e_nml_32[], pl2e_nml_34[],
	pl2e_nml_37[], pl2e_nml_38[], pl2e_nml_33[], pl2e_nml_35[], pl2e_nml_21[], pl2e_nml_22[], pl2e_nml_23[],
	pl2e_nml_23_loop[], pl2e_nml_24[], pl2e_nml_25[], pl2e_nml_26[], pl2e_nml_26_loop[], pl2e_nml_27[],
	pl2e_nml_28[], pl2e_nml_29[], pl2e_nml_29_loop[], pl2e_nml_64[], pl2e_nml_65[], pl2e_nml_66[],
	pl2e_nml_69[], pl2e_nml_70[], pl2e_nml_30[], pl2e_nml_30_loop[], pl2e_nml_31[], pl2e_nml_31_loop[],
	pl2e_nml_39[], pl2e_nml_39_loop[], pl2e_nml_40[], pl2e_nml_36[], pl2e_nml_80[], pl2e_nml_81[],
	pl2e_nml_44[], pl2e_nml_47[], pl2e_nml_47_loop[], pl2e_nml_42[], pl2e_dm_00[], pl2e_dm_01[],
	pl2e_dm_01_loop[], pl2e_dm_02[], pl2e_dm_02_loop[], pl2e_dm_03[], pl2e_dm_03_loop[], pl2e_dm_04[],
	pl2e_dm_04_loop[], pl2e_dm_05[], pl2e_dm_05_loop[], pl2e_dm_06[], pl2e_dm_06_loop[], pl2e_dm_07[],
	pl2e_dm_07_loop[], pl2e_dm_08[], pl2e_dm_08_loop[], pl2e_dm_09[], pl2e_dm_09_loop[], pl2e_dm_34[],
	pl2e_dm_19[], pl2e_dm_19_loop[], pl2e_dm_20[], pl2e_dm_21[], pl2e_dm_22[], pl2e_dm_27[], pl2e_dm_32[],
	pl2e_dm_32_loop[], pl2e_dm_33[], pl2e_dm_33_loop[], pl2e_nml_67[], pl2e_nml_68[], pl2e_nml_61[],
	pl2e_nml_52[], pl2e_dm_44[], pl2e_dm_35[], pl2e_dm_45[], pl2e_dm_23[], pl2e_dm_23_loop[], pl2e_dm_46[],
	pl2e_dm_36[], pl2e_dm_37[], pl2e_dm_39[], pl2e_dm_41[], pl2e_dm_42[], pl2e_dm_24[], pl2e_dm_24_loop[],
	pl2e_dm_26[], pl2e_dm_25[], pl2e_dm_25_loop[], pl2e_dm_47[], pl2e_dm_47_loop[], pl2e_dm_48[],
	pl2e_dm_48_loop[], pl2e_atck_00[], pl2e_atck_04[], pl2e_nml_71[], pl2e_atck_02[], pl2e_atck_05[],
	pl2e_atck_06[], pl2e_atck_07[], pl2e_atck_08[], pl2e_atck_09[], pl2e_atck_10[], pl2e_atck_11[],
	pl2e_nml_72[], pl2e_atck_12[], pl2e_atck_13[], pl2e_atck_14[], pl2e_atck_15[], pl2e_atck_16[],
	pl2e_atck_17[], pl2e_atck_18[], pl2e_atck_18_loop[], pl2e_atck_24[], pl2e_atck_19[], pl2e_atck_20[],
	pl2e_atck_26[], pl2e_atck_21[], pl2e_atck_27[], pl2e_atck_22[], pl2e_atck_28[], pl2e_atck_23[],
	pl2e_nml_50[], pl2e_own_61[], pl2e_own_61_loop[], pl2e_own_62[], pl2e_own_62_loop[], pl2e_own_76[],
	pl2e_own_76_loop[], pl2e_own_63[], pl2e_own_63_loop[], pl2e_own_66[], pl2e_own_66_loop[], pl2e_own_67[],
	pl2e_own_00[], pl2e_own_00_loop[], pl2e_own_14[], pl2e_own_14_loop[], pl2e_own_15[], pl2e_own_15_loop[],
	pl2e_own_16[], pl2e_own_16_loop[], pl2e_own_17[], pl2e_own_17_loop[], pl2e_own_20[], pl2e_own_21[],
	pl2e_own_22[], pl2e_own_57[], pl2e_own_57_loop[], pl2e_own_08[], pl2e_own_08_loop[], pl2e_own_11[],
	pl2e_own_03[], pl2e_unused_00[], pl2e_own_04[], pl2e_own_04_loop[], pl2e_own_05[], pl2e_own_05_loop[],
	pl2e_own_06[], pl2e_own_06_loop[], pl2e_own_07[], pl2e_nml_54[], pl2e_nml_55[], pl2e_nml_56[],
	pl2e_own_55[], pl2e_own_55_loop[], pl2e_own_56[], pl2e_own_56_loop[], pl2e_own_54[], pl2e_own_23[],
	pl2e_own_24[], pl2e_own_26[], pl2e_own_26_loop[], pl2e_own_29[], pl2e_own_29_loop[], pl2e_own_28[],
	pl2e_own_28_loop[], pl2e_own_27[], pl2e_own_27_loop[], pl2e_own_25[], pl2e_own_25_loop[], pl2e_own_34[],
	pl2e_own_41[], pl2e_own_42[], pl2e_own_35[], pl2e_own_38[], pl2e_own_38_loop[], pl2e_own_37[],
	pl2e_own_37_loop[], pl2e_own_43[], pl2e_own_43_loop[], pl2e_own_40[], pl2e_own_40_loop[], pl2e_own_44[],
	pl2e_own_44_loop[], pl2e_own_39[], pl2e_own_39_loop[], pl2e_own_36[], pl2e_own_36_loop[], pl2e_own_45[],
	pl2e_own_46[], pl2e_own_47[], pl2e_own_48[], pl2e_own_48_loop[], pl2e_own_49[], pl2e_own_49_loop[],
	pl2e_own_50[], pl2e_own_50_loop[], pl2e_own_51[], pl2e_own_51_loop[], pl2e_own_52[], pl2e_own_53[],
	pl2e_own_77[], pl2e_own_77_loop[], pl2e_own_78[], pl2e_own_78_loop[], pl2e_own_79[], pl2e_own_79_loop[],
	pl2e_own_81[], pl2e_own_81_loop[], pl2e_own_82[], pl2e_own_82_loop[], pl2e_own_83[], pl2e_own_83_loop[],
	pl2e_own_84[], pl2e_own_84_loop[], pl2e_own_85[], pl2e_own_30[], pl2e_own_31[], pl2e_own_32[],
	pl2e_own_68[], pl2e_own_69[], pl2e_own_70[], pl2e_own_71[], pl2e_own_74[], pl2e_own_75[], pl2e_ef_00[],
	pl2e_ef_01[], pl2e_ef_02[], pl2e_ef_03[], pl2e_ef_04[], pl2e_ef_05[], pl2e_ef_06[], pl2e_ef_07[],
	pl2e_ef_09[], pl2e_ef_10[], pl2e_ef_08[], pl2e_ef_12[], pl2e_ef_12_loop[], pl2e_ef_18[], pl2e_ef_19[],
	pl2e_ef_20[], pl2e_ef_21[], pl2e_ef_22[], pl2e_ef_23[], pl2e_ef_24[], pl2e_ef_25[], pl2e_ef_26[],
	pl2e_ef_27[], pl2e_ef_28[], pl2e_ef_29[], pl2e_ef_30[], pl2e_ef_31[], pl2e_ef_32[], pl2e_ef_33[],
	pl2e_ef_34[], pl2e_ef_35[], pl2e_ef_36[], pl2e_ef_37[], pl2e_ef_38[], pl2e_ef_39[], pl2e_ef_40[],
	pl2e_ef_41[], pl2e_ef_42[], pl2e_ef_43[], pl2e_ef_44[], pl2e_ef_45[], pl2e_ef_46[], pl2e_ef_48[],
	pl2e_shot_16[], pl2e_shot_00[], pl2e_shot_00_loop[], pl2e_shot_01[], pl2e_shot_01_loop[], pl2e_shot_02[],
	pl2e_shot_02_loop[], pl2e_shot_03[], pl2e_shot_03_loop[], pl2e_shot_06[], pl2e_shot_06_loop[],
	pl2e_shot_07[], pl2e_shot_07_loop[], pl2e_shot_08[], pl2e_shot_08_loop[], pl2e_shot_09[], pl2e_shot_10[],
	pl2e_shot_11[], pl2e_shot_13[], pl2e_shot_14[], pl2e_shot_15[], pl2e_unused_01[], pl2e_own_80[],
	pl2e_own_80_loop[], pl2e_own_85_loop[], pl2e_own_86[];
extern const Sint32 *const pl2e_unk_04[], *const pl2e_nml_tbl[], *const pl2e_own_tbl[], *const pl2e_atck_tbl[],
	*const pl2e_dm_tbl[], *const pl2e_ef_tbl[], *const pl2e_shot_tbl[];
extern const Sint32 *const *const pl2e_grp_tbl[];
extern const void *const pl2e_char_head[];

const void *const pl2e_char_head[] = {
	pl2e_grp_tbl, pl2e_unk_04, pl2e_shot_tbl, pl2e_ef_tbl,
};

const Sint32 *const pl2e_unk_04[] = {
	pl2e_nml_00, pl2e_own_55, pl2e_own_56, pl2e_own_38, pl2e_own_40, pl2e_own_41,
	pl2e_own_42, pl2e_own_26, pl2e_own_29, pl2e_own_74, pl2e_own_28, pl2e_own_62,
	pl2e_own_66, 0,
};

const Sint32 *const *const pl2e_grp_tbl[] = {
	pl2e_nml_tbl, pl2e_dm_tbl, pl2e_own_tbl, pl2e_atck_tbl, pl2e_nml_tbl, pl2e_dm_tbl,
	pl2e_own_tbl, pl2e_atck_tbl, pl2e_nml_tbl, pl2e_dm_tbl, pl2e_own_tbl, pl2e_atck_tbl,
};

const Sint32 *const pl2e_nml_tbl[] = {
	pl2e_nml_00, pl2e_nml_01, pl2e_nml_02, pl2e_nml_03, pl2e_nml_04, pl2e_nml_05,
	pl2e_nml_06, pl2e_nml_07, pl2e_nml_08, pl2e_nml_09, pl2e_nml_10, pl2e_nml_11,
	pl2e_nml_12, pl2e_nml_13, pl2e_nml_14, pl2e_nml_15, pl2e_nml_16, pl2e_nml_17,
	pl2e_nml_18, pl2e_nml_19, pl2e_nml_18, pl2e_nml_21, pl2e_nml_22, pl2e_nml_23,
	pl2e_nml_24, pl2e_nml_25, pl2e_nml_26, pl2e_nml_27, pl2e_nml_28, pl2e_nml_29,
	pl2e_nml_30, pl2e_nml_31, pl2e_nml_32, pl2e_nml_33, pl2e_nml_34, pl2e_nml_35,
	pl2e_nml_36, pl2e_nml_37, pl2e_nml_38, pl2e_nml_39, pl2e_nml_40, pl2e_nml_02,
	pl2e_nml_42, pl2e_nml_42, pl2e_nml_44, pl2e_nml_44, pl2e_nml_44, pl2e_nml_47,
	pl2e_nml_47, pl2e_nml_47, pl2e_nml_50, pl2e_nml_51, pl2e_nml_52, pl2e_nml_52,
	pl2e_nml_54, pl2e_nml_55, pl2e_nml_56, pl2e_nml_56, pl2e_nml_50, pl2e_nml_50,
	pl2e_nml_00, pl2e_nml_61, pl2e_nml_62, pl2e_nml_00, pl2e_nml_64, pl2e_nml_65,
	pl2e_nml_66, pl2e_nml_67, pl2e_nml_68, pl2e_nml_69, pl2e_nml_70, pl2e_nml_71,
	pl2e_nml_72, pl2e_nml_00, pl2e_nml_00, pl2e_nml_00, pl2e_nml_00, pl2e_nml_00,
	pl2e_nml_00, pl2e_nml_00, pl2e_nml_80, pl2e_nml_81, 0,
};

const Sint32 *const pl2e_own_tbl[] = {
	pl2e_own_00, pl2e_own_00, pl2e_own_00, pl2e_own_03, pl2e_own_04, pl2e_own_05,
	pl2e_own_06, pl2e_own_07, pl2e_own_08, pl2e_own_08, pl2e_own_08, pl2e_own_11,
	pl2e_own_11, pl2e_own_11, pl2e_own_14, pl2e_own_15, pl2e_own_16, pl2e_own_17,
	pl2e_own_17, pl2e_own_17, pl2e_own_20, pl2e_own_21, pl2e_own_22, pl2e_own_23,
	pl2e_own_24, pl2e_own_25, pl2e_own_26, pl2e_own_27, pl2e_own_28, pl2e_own_29,
	pl2e_own_30, pl2e_own_31, pl2e_own_32, pl2e_own_33, pl2e_own_34, pl2e_own_35,
	pl2e_own_36, pl2e_own_37, pl2e_own_38, pl2e_own_39, pl2e_own_40, pl2e_own_41,
	pl2e_own_42, pl2e_own_43, pl2e_own_44, pl2e_own_45, pl2e_own_46, pl2e_own_47,
	pl2e_own_48, pl2e_own_49, pl2e_own_50, pl2e_own_51, pl2e_own_52, pl2e_own_53,
	pl2e_own_54, pl2e_own_55, pl2e_own_56, pl2e_own_57, pl2e_own_17, pl2e_own_21,
	pl2e_own_21, pl2e_own_61, pl2e_own_62, pl2e_own_63, pl2e_own_63, pl2e_own_63,
	pl2e_own_66, pl2e_own_67, pl2e_own_68, pl2e_own_69, pl2e_own_70, pl2e_own_71,
	pl2e_own_71, pl2e_own_71, pl2e_own_74, pl2e_own_75, pl2e_own_76, pl2e_own_77,
#ifdef CVS2_REV2
	pl2e_own_78, pl2e_own_79, pl2e_own_80, pl2e_own_80, pl2e_own_82, pl2e_own_83,
	pl2e_own_84, pl2e_own_85, pl2e_own_86, pl2e_own_86, 0,
#else
	pl2e_own_78, pl2e_own_79, pl2e_own_79, pl2e_own_81, pl2e_own_82, pl2e_own_83,
	pl2e_own_84, pl2e_own_85, pl2e_own_85, 0,
#endif
};

const Sint32 *const pl2e_atck_tbl[] = {
	pl2e_atck_00, pl2e_atck_00, pl2e_atck_02, pl2e_atck_02, pl2e_atck_04, pl2e_atck_05,
	pl2e_atck_06, pl2e_atck_07, pl2e_atck_08, pl2e_atck_09, pl2e_atck_10, pl2e_atck_11,
	pl2e_atck_12, pl2e_atck_13, pl2e_atck_14, pl2e_atck_15, pl2e_atck_16, pl2e_atck_17,
	pl2e_atck_18, pl2e_atck_19, pl2e_atck_20, pl2e_atck_21, pl2e_atck_22, pl2e_atck_23,
	pl2e_atck_24, pl2e_atck_19, pl2e_atck_26, pl2e_atck_27, pl2e_atck_28, pl2e_atck_23,
	0,
};

const Sint32 *const pl2e_dm_tbl[] = {
	pl2e_dm_00, pl2e_dm_01, pl2e_dm_02, pl2e_dm_03, pl2e_dm_04, pl2e_dm_05,
	pl2e_dm_06, pl2e_dm_07, pl2e_dm_08, pl2e_dm_09, pl2e_nml_21, pl2e_nml_22,
	pl2e_nml_23, pl2e_nml_24, pl2e_nml_25, pl2e_nml_26, pl2e_nml_27, pl2e_nml_28,
	pl2e_nml_29, pl2e_dm_19, pl2e_dm_20, pl2e_dm_21, pl2e_dm_22, pl2e_dm_23,
	pl2e_dm_24, pl2e_dm_25, pl2e_dm_26, pl2e_dm_27, pl2e_dm_19, pl2e_dm_21,
	pl2e_nml_30, pl2e_nml_31, pl2e_dm_32, pl2e_dm_33, pl2e_dm_34, pl2e_dm_35,
	pl2e_dm_36, pl2e_dm_37, pl2e_dm_37, pl2e_dm_39, pl2e_dm_39, pl2e_dm_41,
	pl2e_dm_42, pl2e_nml_52, pl2e_dm_44, pl2e_dm_45, pl2e_dm_46, pl2e_dm_47,
	pl2e_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl2e_appear2, pl2e_cpu_appear5, pl2e_spc3_ng, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set; nml 63: blocking_set (63 + no) */
const Sint32 pl2e_nml_00[] = {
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
};

const Sint32 pl2e_nml_00_loop[] = {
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
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00_loop ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl2e_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl2e_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl2e_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl2e_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   198,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl2e_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl2e_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   127,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl2e_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   203,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   174,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl2e_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl2e_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_17_loop ),
};

/* own 33: pl2e_sp62 */
const Sint32 pl2e_own_33[] = {
	CG_FRAME(     5,          0,    0,    0,   196, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_33_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl2e_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl2e_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   194,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl2e_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   193,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_19_loop ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl2e_nml_62[] = {
	CG_FRAME(     4,          0,    0,    1,   205,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   207,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   196,     -1,  74,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl2e_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl2e_nml_34[] = {
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl2e_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   221,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   222,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   224,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   226,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   228,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl2e_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl2e_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl2e_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2e_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl2e_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2e_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl2e_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl2e_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl2e_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl2e_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl2e_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_29_loop ),
};

const Sint32 pl2e_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   342,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   344,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   343,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: max_start_set */
const Sint32 pl2e_nml_69[] = {
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl2e_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl2e_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   244,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   248,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  73,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl2e_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   201,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl2e_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl2e_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* nml 36: pl2e_appear0 */
const Sint32 pl2e_nml_36[] = {
	CG_FRAME(    50,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293, 0x3024,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl2e_appear0 */
const Sint32 pl2e_nml_80[] = {
	CG_FRAME(     4,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: pl2e_cpu_appear4 */
const Sint32 pl2e_nml_81[] = {
	CG_FRAME(    52,          0,    0,    0,   323, 0xf003,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330, 0x3031,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 44: pl2e_win2 */
const Sint32 pl2e_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   303, 0x3012,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308, 0x3025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 47: pl2e_win2 */
const Sint32 pl2e_nml_47[] = {
	CG_FRAME(     8,          0,    0,    0,   727, 0x3012,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   729,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   730,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_nml_47_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   731,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   732,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   733,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   734,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   733,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   732,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_47_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl2e_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   791,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   792,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   793,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   794,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   795,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   796,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   797,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   798,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   799,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   829,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   828,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   831,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   830,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   808,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   809,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   810,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   811,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   812,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   813,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   814,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   815,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   816,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   817,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   818,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   805,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   806,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   807,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   804,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_00 ),
};

const Sint32 pl2e_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   791,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   792,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2e_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   791,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_01_loop ),
};

const Sint32 pl2e_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   792,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   793,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   792,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2e_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   791,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl2e_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   793,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   794,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   793,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   792,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl2e_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   791,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_03_loop ),
};

const Sint32 pl2e_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   795,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   796,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2e_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   795,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2e_dm_04_loop ),
};

const Sint32 pl2e_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   796,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   797,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   796,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2e_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   795,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2e_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl2e_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   797,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   798,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   797,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   796,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl2e_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   795,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl2e_dm_06_loop ),
};

const Sint32 pl2e_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   800,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   801,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2e_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   800,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2e_dm_07_loop ),
};

const Sint32 pl2e_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   801,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   802,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   801,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2e_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   800,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2e_dm_08_loop ),
};

const Sint32 pl2e_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   802,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   803,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   802,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   801,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl2e_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   800,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl2e_dm_09_loop ),
};

const Sint32 pl2e_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   797,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl2e_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   809,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl2e_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   810,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl2e_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl2e_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   813,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   814,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl2e_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   815,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2e_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl2e_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   816,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   817,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl2e_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   818,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl2e_dm_27 ),
};

const Sint32 pl2e_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   799,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   799,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_32_loop ),
};

const Sint32 pl2e_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   797,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   829,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   828,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   831,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   830,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   829,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   828,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   831,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   830,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   810,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl2e_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   811,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl2e_dm_33_loop ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl2e_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   243,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   243,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   243,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl2e_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   638,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   638,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   638,     -1,  11,    0,   0,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl2e_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   345,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   347,     -1,  72,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl2e_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   266,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl2e_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl2e_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   844,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   845,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   805,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   806,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   807,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_23_loop ),
};

const Sint32 pl2e_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   804,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   816,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   817,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_27 ),
};

/* dm 36: dm_vec0 */
const Sint32 pl2e_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   808,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl2e_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   809,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl2e_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   810,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl2e_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   811,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl2e_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   812,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl2e_dm_42 ),
};

const Sint32 pl2e_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   809,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   810,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   811,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   819,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   820,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   821,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   822,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   193,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   194,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl2e_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   823,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   824,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   825,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   826,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   827,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   826,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   825,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   824,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl2e_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl2e_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   832,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   833,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   834,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   835,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   836,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   837,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   838,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   839, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   840,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   841,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   842,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   843,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   816, 0x1432,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   815,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   816,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   817,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   818,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_47_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl2e_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   791,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   832,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   833,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   834,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   835,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   836,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   837,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   838,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   839, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   840,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   841,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   842,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   843,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   816, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   815,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   816,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   817,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   818,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_dm_48_loop ),
};

const Sint32 pl2e_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351, 0x1120,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,  28,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  28,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,  29,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   363,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl2e_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,  29,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   363,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x1221,  75,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  76,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   480,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   19,    0,   388,     -1,  30,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,  30,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   390,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,   392,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   395,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  32,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   397,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398, 0x1123,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  33,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  33,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1224,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,  32,   75,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   370,     -1,  32,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487, 0x1224,  77,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,  78,   44,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  78,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   494,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_10[] = {
	CG_FRAME(     1,          0,    0,    0,   374,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   375, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   376,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  34,   21,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  34,   21,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   379,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_11[] = {
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  35,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,  36,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  36,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   410,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl2e_nml_72[] = {
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  35,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,  36,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  36,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   410,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416, 0x1120,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  37,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  37,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   497,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,  38,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  38,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   502,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   503,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   504,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   504,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   422,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   423, 0x1322,  79,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  80,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  81,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  81,   74,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,  79,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   433,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   434,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   435, 0x1123,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   436,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   437,     -1,  39,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   438,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   439,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   439,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   506,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   508,     -1,  82,   45,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,  82,   45,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   510,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   442,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   446,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   447,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   448,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   449,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   3,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x1120,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  57,   13,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   13,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_atck_18_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   3,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   194,     -1,   3,    0,   3,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   3,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452, 0x1120,   3,    0,   0,     7,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  57,   17,   4,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  57,   17,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   451,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   514,     -1,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515, 0x1221,   3,    0,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   516,     -1,  83,   77,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   517,     -1,  83,   77,   0,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   518,     -1,  83,    0,   3,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   519,     -1,   3,    0,   3,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457, 0x1322,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  41,   15,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  41,   15,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   461,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457, 0x1322,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  41,   19,   0,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  41,   19,   0,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   461,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463, 0x1123,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,   14,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   14,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   526,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_27[] = {
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463, 0x1123,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,   18,   4,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  58,   18,   0,     1,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   526,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523,     -1,  42,   16,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524,     -1,  42,   16,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,  42,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   526,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_28[] = {
	CG_FRAME(     2,          0,    0,    0,   520,     -1,   3,    0,   0,     2,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521,     -1,   3,    0,   0,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522, 0x1224,   3,    0,   0,    17,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523,     -1,  42,   20,   0,    19,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524,     -1,  42,   20,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,  42,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   526,     -1,   3,    0,   3,     8,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

const Sint32 pl2e_atck_23[] = {
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   3,    0,   0,    15,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   468,     -1,   3,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   469, 0x1325,   3,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  84,   76,   4,    25,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   471,     -1,  84,   76,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,  84,   76,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   473,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   475,     -1,   3,    0,   3,    11,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_atck_18_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl2e_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_nml_00 ),
};

/* own 61: pl2e_spc0 */
const Sint32 pl2e_own_61[] = {
	CG_FRAME(     3,          0,    0,    0,   723,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   723, 0x3010,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   723, 0x3026,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_61_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   724,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   723,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_61_loop ),
};

/* own 62: pl2e_spc3_ok */
const Sint32 pl2e_own_62[] = {
	CG_FRAME(     1,          0,    0,    0,   726, 0x301c,   0,    0,   3,     0,   0,     0,   0,        0,    49,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   727,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   728,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   729,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   730,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   731,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   732,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   733,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   734,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_62_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   734,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_62_loop ),
};

/* own 76: pl2e_spe0 */
const Sint32 pl2e_own_76[] = {
	CG_FRAME(     4,          0,    0,    0,   303, 0x3019,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307, 0x3026,   9,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_76_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   724,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   723,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_76_loop ),
};

/* own 63: pl2e_spd0 (63 + atck_level) */
const Sint32 pl2e_own_63[] = {
	CG_FRAME(     3,          0,    0,    0,   736,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   736, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737, 0x300a,  85,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   738, 0x1022,  85,   88,   4,     0,   0,     0,   0,        0,    50,      0,    0,     0 ),
	0x00000002,
	0xffff02e3,
#ifndef CVS2_REV2
	0x00045855,
#endif
};

const Sint32 pl2e_own_63_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(    85, 0x18 | FRAME_END,    4,    0,     0, 0x0000,  50,    0,   0,     0,   2,     0,   0,        0,   228,      2,  255,   255 ),
};

const Sint32 pl2e_unused_00[] = {	/* nothing reaches it */
	0x00045855,
	0x00000000,
	0x00000032,
	0x0100000a,
	0xffff02e5,
	0x00030055,
	0x00000000,
	0x00000032,
	0x00000006,
	0xffff0161,
	0x00030055,
	0x00000000,
	0x00000000,
	0x00000006,
	0xffff0162,
	0x00030001,
	0x00000000,
	0x00000000,
	0x00000006,
	0xffff0163,
	0x00030001,
	0x00000000,
	0x00000000,
	0x00004006,
	0xffff007f,
	0x00030001,
#else
	CG_FRAME(     0,          0,    0,    0,    50, 0x0000,   2,    0,   0,     0, 228,     2,  -1,      255,    85,     88,    4,     0 ),
	CG_FRAME(     0,          0,    0,    0,    50, 0x0000,  10,    0,   0,     1, 229,     2,  -1,      255,    85,      0,    3,     0 ),
	CG_FRAME(     0,          0,    0,    0,    50, 0x0000,   6,    0,   0,     0,  97,     1,  -1,      255,    85,      0,    3,     0 ),
	CG_FRAME(     0,          0,    0,    0,     0, 0x0000,   6,    0,   0,     0,  98,     1,  -1,      255,     1,      0,    3,     0 ),
	CG_FRAME(     0,          0,    0,    0,     0, 0x0000,   6,    0,   0,     0,  99,     1,  -1,      255,     1,      0,    3,     0 ),
	CG_FRAME(     0,          0,    0,    0,     0, 0x0000,   6,   64,   0,     0, 127,     0,  -1,      255,     1,      0,    3,     0 ),
#endif
	0x00000000,
	0x00000000,
};

/* own 66: pl2e_spd3 */
const Sint32 pl2e_own_66[] = {
	CG_FRAME(    80,          0,    0,    0,   741,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    50,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   742,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    51,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   743,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    52,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   744,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    53,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   745,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    54,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    55,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    56,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   748, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
};

const Sint32 pl2e_own_66_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    58,      0,    0,     0 ),
	CG_NEXT( pl2e_own_66_loop ),
};

/* own 67: pl2e_spd5 */
const Sint32 pl2e_own_67[] = {
	CG_FRAME(     4,          0,    0,    1,   748,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    57,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   762,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   763,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   764,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   765,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   765,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   527, 0x3018,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   530,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   531,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   534, 0x3028,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  43,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_00_loop ),
};

/* own 14: pl2e_sp30 (14 + atck_level) */
const Sint32 pl2e_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,   544, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   546,     -1,  44,   59,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  55,   60,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  56,   61,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_14_loop ),
};

const Sint32 pl2e_own_15[] = {
	CG_FRAME(     3,          0,    0,    1,   544, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   28,    1,   546,     -1,  44,   71,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  55,   72,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  56,   73,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_15_loop ),
};

const Sint32 pl2e_own_16[] = {
	CG_FRAME(     2,          0,    0,    1,   544, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   546,     -1,   9,   62,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  45,   63,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  56,    0,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  56,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#else
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  56,   64,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#endif
};

const Sint32 pl2e_own_16_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  56,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  56,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#else
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#endif
	CG_NEXT( pl2e_own_16_loop ),
};

/* own 17: pl2e_sp31 (17 + atck_level); own 58: pl2e_spb1 */
const Sint32 pl2e_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_17_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   553,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   554,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_17_loop ),
};

/* own 20: pl2e_sp32 (20 + atck_level) */
const Sint32 pl2e_own_20[] = {
	CG_FRAME(     8,          0,    0,    0,   196, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl2e_spb2 */
const Sint32 pl2e_own_21[] = {
	CG_FRAME(     7,          0,    0,    0,   196, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_22[] = {
	CG_FRAME(     6,          0,    0,    0,   196, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 57: pl2e_spb0 */
const Sint32 pl2e_own_57[] = {
	CG_FRAME(     3,          0,    0,    1,   544, 0x301a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545, 0x1025,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   28,    1,   546,     -1,  44,   78,   2,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  55,   79,   2,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  56,   80,   2,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_57_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  56,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_57_loop ),
};

#ifdef CVS2_REV2
/* own 77: pl2e_sp31 */
const Sint32 pl2e_own_77[] = {
	CG_FRAME(     2,          0,    0,    0,   551,     -1,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616, 0x3029,  45,   64,   2,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616, 0x1025,  45,   64,   2,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  45,  102,   2,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   623,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   624,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

#endif
/* own 8: pl2e_sp20 (8 + atck_level) */
const Sint32 pl2e_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   350, 0x3019,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   555, 0x302a,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   556,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   558,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_08_loop ),
};

/* own 11: pl2e_sp22 (11 + atck_level) */
const Sint32 pl2e_own_11[] = {
	CG_FRAME(    16,          0,    0,    0,   556,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl2e_sp10 */
const Sint32 pl2e_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   559, 0x301d,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   564,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

#ifdef CVS2_REV2
const Sint32 pl2e_unused_01[] = {	/* nothing reaches it */
#else
const Sint32 pl2e_unused_00[] = {	/* nothing reaches it */
#endif
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifdef CVS2_REV2
	CG_NEXT( pl2e_unused_01 ),
#else
	CG_NEXT( pl2e_unused_00 ),
#endif
};

/* own 4: pl2e_sp11, pl2e_sp12 (4 + wave_level) */
const Sint32 pl2e_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_04_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_04_loop ),
};

const Sint32 pl2e_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   569, 0x300f,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_05_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   573,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_05_loop ),
};

const Sint32 pl2e_own_06[] = {
	CG_FRAME(     1,          0,    0,    0,   574,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_06_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   577,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_06_loop ),
};

/* own 7: pl2e_sp12 */
const Sint32 pl2e_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   578, 0x301e,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   579, 0x302c,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   584,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   585,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,  48,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,  47,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   591,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl2e_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl2e_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl2e_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 55: pl2e_nage0 */
const Sint32 pl2e_own_55[] = {
	CG_FRAME(    15,          0,    0,    0,   766, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   769, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,    37,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    38,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    39,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   769,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   770,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   771,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    42,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    36,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   772,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    44,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   773,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    45,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   774, 0x1002,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   774, 0x3009,   1,    0,   3,     0,   0,     0,   0,        0,    46,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   775,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   776,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   777,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   778,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_55_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   778,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_55_loop ),
};

/* own 56: pl2e_nage0 */
const Sint32 pl2e_own_56[] = {
	CG_FRAME(    15,          0,    0,    0,   779, 0x102b,   1,    0,   3,     0,   0,     0,   0,        0,    47,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   780, 0x3006,   1,    0,   3,     0,   0,     0,   0,        0,    48,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   781,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   782, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   783,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   784,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   785,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    3,    0,   786,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   787,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   788,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   789,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   790,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_56_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   790,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_56_loop ),
};

/* own 54: pl2e_spa0 */
const Sint32 pl2e_own_54[] = {
	CG_FRAME(     7,          0,    0,    0,   271, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 23: pl2e_sp40 */
const Sint32 pl2e_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   592,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   593,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   594, 0x3008,   1,    0,   0,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
};

/* own 24: pl2e_sp41 */
const Sint32 pl2e_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   595,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597, 0x1436,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601, 0x1436,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   602,     -1,  49,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_24 ),
};

/* own 26: pl2e_sp42 */
const Sint32 pl2e_own_26[] = {
	CG_FRAME(    10,          0,    0,    1,   598, 0x301b,   1,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   599, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
};

const Sint32 pl2e_own_26_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   599,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_NEXT( pl2e_own_26_loop ),
};

/* own 29: pl2e_sp45 */
const Sint32 pl2e_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,   603, 0x1430,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603, 0x3032,   1,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
};

const Sint32 pl2e_own_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   603,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_NEXT( pl2e_own_29_loop ),
};

/* own 28: pl2e_sp45 */
const Sint32 pl2e_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   606, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   606, 0x1051,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_28_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_28_loop ),
};

/* own 27: pl2e_sp42 */
const Sint32 pl2e_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_27_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   614,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_27_loop ),
};

/* own 25: pl2e_sp42 */
const Sint32 pl2e_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   605, 0x1022,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_25_loop ),
};

/* own 34: pl2e_sp70 */
const Sint32 pl2e_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   592,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   593, 0x301c,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   593,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   594, 0x300d,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   594,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 41: pl2e_sp77 */
const Sint32 pl2e_own_41[] = {
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   606, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   606, 0x1051,   1,    0,   0,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   608,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   611,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   612,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
};

/* own 42: pl2e_sp78 */
const Sint32 pl2e_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   780,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   781, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
};

/* own 35: pl2e_sp73 */
const Sint32 pl2e_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   595,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597, 0x1436,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601, 0x1436,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   602,     -1,  49,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_35 ),
};

/* own 38: pl2e_sp74 */
const Sint32 pl2e_own_38[] = {
	CG_FRAME(     6,          0,    0,    1,   598, 0x300f,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   599, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl2e_own_38_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   599,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl2e_own_38_loop ),
};

/* own 37: pl2e_sp74 */
const Sint32 pl2e_own_37[] = {
	CG_FRAME(     6,          0,    0,    1,   598,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   599, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   599, 0x300a,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl2e_own_37_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   599,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl2e_own_37_loop ),
};

/* own 43: pl2e_sp79 */
const Sint32 pl2e_own_43[] = {
	CG_FRAME(     6,          0,    0,    1,   598, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
};

const Sint32 pl2e_own_43_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   599,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_NEXT( pl2e_own_43_loop ),
};

/* own 40: pl2e_sp77, pl2e_sp7a */
const Sint32 pl2e_own_40[] = {
	CG_FRAME(     1,          0,    0,    0,   603, 0x3032,   1,    0,   0,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603, 0x1430,   1,    0,   0,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
};

const Sint32 pl2e_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   603,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   604,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_NEXT( pl2e_own_40_loop ),
};

/* own 44: pl2e_sp7a */
const Sint32 pl2e_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   605, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606, 0x1435,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_44_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_44_loop ),
};

/* own 39: pl2e_sp74 */
const Sint32 pl2e_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_39_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   614,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_39_loop ),
};

/* own 36: pl2e_sp74 */
const Sint32 pl2e_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   605, 0x1025,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_36_loop ),
};

/* own 45: pl2e_sp50 (45 + atck_level), pl2e_sp90 (45 + atck_level) */
const Sint32 pl2e_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   702, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   703,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   704,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   705,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x3020,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   18,    18 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x3029,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   18,    18 ),
	CG_FRAME(     2,          0,    0,    0,   676, 0x1025,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   19,    19 ),
	CG_FRAME(     2,          0,    0,    0,   677,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   20,    20 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   21,    21 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,   40,   4,     0,   0,     0,   0,        0,     0,      0,   22,    22 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,  35,    0,   4,     0,   0,     0,   0,        0,     0,      0,   23,    23 ),
	CG_FRAME(     2,          0,    0,    0,   680,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   24,    24 ),
	CG_FRAME(     2,          0,    0,    0,   681,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   25,    25 ),
	CG_FRAME(     2,          0,    0,    0,   682,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   683,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,    26 ),
	CG_FRAME(     2,          0,    0,    0,   684,     -1,  51,   42,   4,     0,   0,     0,   0,        0,     0,      0,   27,    27 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x3029,  51,   42,   4,     0,   0,     0,   0,        0,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x1025,  50,    0,   4,     0,   0,     0,   0,        0,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   686,     -1,  50,    0,   4,     0,   0,     0,   0,        0,     0,      0,   29,    29 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,   30,    30 ),
	CG_FRAME(     1,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,    31 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   702, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   703,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   704,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   705,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   705,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x3020,  36,   46,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x1025,  36,   46,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676, 0x3029,  36,   46,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677,     -1,  35,   47,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   681,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   682,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   683,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   684,     -1,  51,   48,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685,     -1,  50,   49,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x1025,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   686, 0x3029,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 47: pl2e_sp51 (47 + atck_level) */
const Sint32 pl2e_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   702, 0x301f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   703,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   704,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   705,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   705,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x3020,  36,   52,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x1025,  36,   52,   4,     0,   0,     0,   0,        0,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   676, 0x3029,  36,   52,   0,     0,   0,     0,   0,        0,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   677,     -1,  35,   53,   0,     0,   0,     0,   0,        0,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   678,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   681,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   682,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   683,     -1,  51,    0,   0,     0,   0,     0,   0,        0,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   684,     -1,  51,   54,   0,     0,   0,     0,   0,        0,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685,     -1,  50,   55,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x1025,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   686, 0x3029,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   414,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 48: pl2e_sp93 (48 + atck_level) */
const Sint32 pl2e_own_48[] = {
	CG_FRAME(     6,          0,    0,    1,   544,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   546,     -1,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x143c,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  45,   43,   4,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_48_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_48_loop ),
};

/* own 49: pl2e_sp52 (49 + atck_level) */
const Sint32 pl2e_own_49[] = {
	CG_FRAME(     4,          0,    0,    1,   544,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   545,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   546,     -1,  45,   50,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  45,   51,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  45,   51,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_49_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_49_loop ),
};

const Sint32 pl2e_own_50[] = {
	CG_FRAME(     4,          0,    0,    1,   544,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   545,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   546,     -1,  45,   56,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547, 0x143c,  45,   57,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x143c,  45,   57,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x3029,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_50_loop ),
};

/* own 51: pl2e_sp94 */
const Sint32 pl2e_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

const Sint32 pl2e_own_51_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   553,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   554,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_51_loop ),
};

/* own 52: pl2e_sp95 */
const Sint32 pl2e_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   196, 0x1441,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl2e_sp94 */
const Sint32 pl2e_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   551,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   615,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616, 0x3029,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,    0,   616, 0x1025,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  45,   58,   0,     0,   0,     0,   0,        0,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   39,     0 ),
	CG_FRAME(     3,          0,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   623,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   624,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

#ifdef CVS2_REV2
const Sint32 pl2e_own_78[] = {
#else
/* own 77: pl2e_sp31 */
const Sint32 pl2e_own_77[] = {
#endif
	CG_FRAME(     2,          0,    0,    1,   544,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   545,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   546,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
};

#ifdef CVS2_REV2
const Sint32 pl2e_own_78_loop[] = {
#else
const Sint32 pl2e_own_77_loop[] = {
#endif
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   549,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#ifndef CVS2_REV2
	CG_NEXT( pl2e_own_77_loop ),
};

const Sint32 pl2e_own_78[] = {
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   616,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_78_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   624,     -1,  45,    0,  48,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#endif
	CG_NEXT( pl2e_own_78_loop ),
};

const Sint32 pl2e_own_79[] = {
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   616,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_79_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   624,     -1,  45,    0,  48,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#else
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   624,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
#endif
	CG_NEXT( pl2e_own_79_loop ),
};

#ifdef CVS2_REV2
const Sint32 pl2e_own_80[] = {
	CG_FRAME(     5,          0,    0,    0,   615,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   616,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   617,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   619,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   618,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   623,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
const Sint32 pl2e_own_81[] = {
	CG_FRAME(     4,          0,    0,    0,   559, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   561, 0x1052,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
};

#ifdef CVS2_REV2
const Sint32 pl2e_own_80_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   624,     -1,  45,    0,   0,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_NEXT( pl2e_own_80_loop ),
#else
const Sint32 pl2e_own_81_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_81_loop ),
#endif
};

const Sint32 pl2e_own_82[] = {
	CG_FRAME(     4,          0,    0,    0,   559, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   561, 0x1052,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_82_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_82_loop ),
};

const Sint32 pl2e_own_83[] = {
	CG_FRAME(     4,          0,    0,    0,   559, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   561, 0x1052,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564, 0x302d,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_83_loop[] = {
#endif
	CG_FRAME(     3,          0,    0,    0,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#ifndef CVS2_REV2
	CG_NEXT( pl2e_own_82_loop ),
};

const Sint32 pl2e_own_83[] = {
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   633, 0x300a,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   633, 0x302c,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_83_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   634,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   635,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   636,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl2e_own_83_loop ),
};

const Sint32 pl2e_own_84[] = {
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   633, 0x300a,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   633, 0x302c,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_84_loop[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    1,   634,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   635,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   636,     -1,  53,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#else
	CG_FRAME(     4,          0,    0,    1,   634,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   635,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   636,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
#endif
	CG_NEXT( pl2e_own_84_loop ),
};

const Sint32 pl2e_own_85[] = {
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   633, 0x300a,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   633, 0x302c,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_85_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   634,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   635,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   636,     -1,  53,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_own_85_loop ),
};

const Sint32 pl2e_own_86[] = {
#endif
	CG_FRAME(     1,          0,    0,    0,   588,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   588,     -1,  53,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   590,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   591,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl2e_sp60 (30 + atck_level) */
const Sint32 pl2e_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   637, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   640, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   643, 0x302d,  52,   81,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   643, 0x300a,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   643, 0x302c,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   644,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   645,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   645,     -1,  52,   36,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   637, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   640, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   643, 0x300a,  52,   82,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   644, 0x302d,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   644, 0x302c,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   645,     -1,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   645,     -1,  52,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   637, 0x300f,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    1,   640, 0x1052,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   643, 0x300a,  52,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   644, 0x302d,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   644, 0x302c,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   645,     -1,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   645,     -1,  52,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 68: pl2e_sp80 (68 + atck_level) */
const Sint32 pl2e_own_68[] = {
	CG_FRAME(     1,          0,    0,    0,   649,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   650,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   651,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   652,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_69[] = {
	CG_FRAME(     1,          0,    0,    0,   649,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   650,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   651,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   652,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_own_70[] = {
	CG_FRAME(     2,          0,    0,    0,   649,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   650,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   651,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   652,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x143c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   654, 0x300c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 71: pl2e_sp81 (71 + atck_level) */
const Sint32 pl2e_own_71[] = {
	CG_FRAME(     1,          0,    0,    3,   655,     -1,  64,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   655,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   655,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   655,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   655,     -1,  68,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   655,     -1,  69,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   655,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   655,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   655,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   655,     -1,  71,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 74: pl2e_sp82 */
const Sint32 pl2e_own_74[] = {
	CG_FRAME(     4,          0,    0,    0,   656,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657, 0x300f,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   658, 0x3030,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   660, 0x3031,   1,    0,   3,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   661, 0x1051,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   661,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 75: pl2e_sp82 */
const Sint32 pl2e_own_75[] = {
	CG_FRAME(     4,          0,    0,    0,   656, 0x300e,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657, 0x1021,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   355,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl2e_ef_tbl[] = {
	pl2e_ef_00, pl2e_ef_01, pl2e_ef_02, pl2e_ef_03, pl2e_ef_04, pl2e_ef_05,
	pl2e_ef_06, pl2e_ef_07, pl2e_ef_08, pl2e_ef_09, pl2e_ef_10, pl2e_ef_00,
	pl2e_ef_12, pl2e_ef_00, pl2e_ef_00, pl2e_ef_00, pl2e_ef_00, pl2e_ef_00,
	pl2e_ef_18, pl2e_ef_19, pl2e_ef_20, pl2e_ef_21, pl2e_ef_22, pl2e_ef_23,
	pl2e_ef_24, pl2e_ef_25, pl2e_ef_26, pl2e_ef_27, pl2e_ef_28, pl2e_ef_29,
	pl2e_ef_30, pl2e_ef_31, pl2e_ef_32, pl2e_ef_33, pl2e_ef_34, pl2e_ef_35,
	pl2e_ef_36, pl2e_ef_37, pl2e_ef_38, pl2e_ef_39, pl2e_ef_40, pl2e_ef_41,
	pl2e_ef_42, pl2e_ef_43, pl2e_ef_44, pl2e_ef_45, pl2e_ef_46, pl2e_ef_00,
	pl2e_ef_48, 0,
};

const Sint32 pl2e_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl2e_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl2e_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl2e_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl2e_ef_04[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   687,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   688,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   689,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   690,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   691,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   692,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   693,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   694,     -1 ),
};

const Sint32 pl2e_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   695,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   696,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   697,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   698,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   699,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   700,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   701,     -1 ),
};

const Sint32 pl2e_ef_07[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   625,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   626,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   627,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   628,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   629,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   630,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   631,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   632,     -1 ),
};

const Sint32 pl2e_ef_09[] = {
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
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_10[] = {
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
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_08[] = {
	CG_FRAME(     2,          0,    0,    1,    65,     -1,   2,    0,   0,     1,  66,     0,  -1,      255,     2,      0,    0,     1 ),
	0xffff0043,
	0x01004002,
	0xffff0044,
};

const Sint32 pl2e_ef_12[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_12_loop[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl2e_ef_12_loop ),
};

const Sint32 pl2e_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   687,     -1 ),
};

const Sint32 pl2e_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   688,     -1 ),
};

const Sint32 pl2e_ef_20[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   689,     -1 ),
};

const Sint32 pl2e_ef_21[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   690,     -1 ),
};

const Sint32 pl2e_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   691,     -1 ),
};

const Sint32 pl2e_ef_23[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   692,     -1 ),
};

const Sint32 pl2e_ef_24[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   693,     -1 ),
};

const Sint32 pl2e_ef_25[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   694,     -1 ),
};

const Sint32 pl2e_ef_26[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   695,     -1 ),
};

const Sint32 pl2e_ef_27[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   696,     -1 ),
};

const Sint32 pl2e_ef_28[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   697,     -1 ),
};

const Sint32 pl2e_ef_29[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   698,     -1 ),
};

const Sint32 pl2e_ef_30[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   699,     -1 ),
};

const Sint32 pl2e_ef_31[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   700,     -1 ),
};

const Sint32 pl2e_ef_32[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   701,     -1 ),
};

const Sint32 pl2e_ef_33[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   625,     -1 ),
};

const Sint32 pl2e_ef_34[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   626,     -1 ),
};

const Sint32 pl2e_ef_35[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   627,     -1 ),
};

const Sint32 pl2e_ef_36[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   628,     -1 ),
};

const Sint32 pl2e_ef_37[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   629,     -1 ),
};

const Sint32 pl2e_ef_38[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   630,     -1 ),
};

const Sint32 pl2e_ef_39[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   631,     -1 ),
};

const Sint32 pl2e_ef_40[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   632,     -1 ),
};

const Sint32 pl2e_ef_41[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   666,     -1 ),
};

const Sint32 pl2e_ef_42[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   667,     -1 ),
};

const Sint32 pl2e_ef_43[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   668,     -1 ),
};

const Sint32 pl2e_ef_44[] = {
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   4,    0,   0,     0, 155,     2,  -1,      255,     4,    128,    0,     0 ),
	0xffff029c,
#ifdef CVS2_REV2
	0x00007680,
#else
	0x00007550,
#endif
};

const Sint32 pl2e_ef_45[] = {
	CG_EF_FRAME(     4,          0,    0,    2,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_46[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl2e_ef_48[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    64,     -1 ),
	CG_NEXT( pl2e_ef_48 ),
};

const Sint32 *const pl2e_shot_tbl[] = {
	pl2e_shot_00, pl2e_shot_01, pl2e_shot_02, pl2e_shot_03, pl2e_shot_03, pl2e_shot_03,
	pl2e_shot_06, pl2e_shot_07, pl2e_shot_08, pl2e_shot_09, pl2e_shot_10, pl2e_shot_11,
	pl2e_shot_11, pl2e_shot_13, pl2e_shot_14, pl2e_shot_15, pl2e_shot_16, 0,
};

const Sint32 pl2e_shot_16[] = {
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_16 ),
};

const Sint32 pl2e_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    34,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_00_loop ),
};

const Sint32 pl2e_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    34,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_01_loop ),
};

const Sint32 pl2e_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    34,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_02_loop ),
};

const Sint32 pl2e_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   4,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     2,     -1,   4,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_03_loop ),
};

const Sint32 pl2e_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_06_loop ),
};

const Sint32 pl2e_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_07_loop ),
};

const Sint32 pl2e_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_08_loop ),
};

const Sint32 pl2e_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_09 ),
};

const Sint32 pl2e_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    60,     -1,   5,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl2e_shot_10 ),
};

const Sint32 pl2e_shot_11[] = {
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
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   104,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_13[] = {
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
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   126,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_14[] = {
	CG_FRAME(     1,          0,    0,    1,    41,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    42,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    43,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    44,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    45,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    46,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    47,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    48,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    49,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    50,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    51,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    52,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    53,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    54,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    55,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    56,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl2e_shot_15[] = {
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

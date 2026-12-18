/* Vega (the claw) (fighter 08): the animations, PL08_TBL.BIN on the Dreamcast. PL_ADRS's
   bin_tbl points here, at its head (PL_CHAR_HEAD).

   pl08_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (shell_char_set) and the effects' (ef_char_set)
   pl08_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl08.c), 3 atck:
                         the normal attacks (pl_atck_nml); the eight after those are the four again.
   pl08_GROUP_tbl     a group's animations
   pl08_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl08_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl08_shot_NN, pl08_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl08_unused_NN     frames that nothing reaches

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

extern const Sint32 pl08_nml_00[], pl08_nml_01[], pl08_nml_02[], pl08_nml_03[], pl08_nml_04[], pl08_nml_05[],
	pl08_nml_06[], pl08_nml_07[], pl08_nml_08[], pl08_nml_09[], pl08_nml_10[], pl08_nml_11[], pl08_nml_12[],
	pl08_nml_13[], pl08_nml_14[], pl08_nml_15[], pl08_nml_16[], pl08_nml_17[], pl08_nml_18[], pl08_nml_51[],
	pl08_nml_19[], pl08_nml_20[], pl08_nml_60[], pl08_own_07[], pl08_nml_62[], pl08_nml_62_loop[],
	pl08_nml_32[], pl08_nml_34[], pl08_nml_37[], pl08_nml_38[], pl08_nml_33[], pl08_nml_35[], pl08_nml_21[],
	pl08_nml_22[], pl08_nml_23[], pl08_nml_23_loop[], pl08_nml_24[], pl08_nml_25[], pl08_nml_26[],
	pl08_nml_26_loop[], pl08_nml_27[], pl08_nml_28[], pl08_nml_29[], pl08_nml_64[], pl08_nml_65[],
	pl08_nml_66[], pl08_nml_69[], pl08_nml_70[], pl08_nml_67[], pl08_nml_67_loop[], pl08_nml_68[],
	pl08_nml_61[], pl08_nml_30[], pl08_nml_30_loop[], pl08_dm_31[], pl08_nml_31[], pl08_nml_36[],
	pl08_nml_80[], pl08_nml_81[], pl08_nml_82[], pl08_nml_44[], pl08_nml_45[], pl08_nml_46[], pl08_nml_47[],
	pl08_nml_48[], pl08_nml_42[], pl08_dm_00[], pl08_dm_01[], pl08_dm_01_loop[], pl08_dm_02[],
	pl08_dm_02_loop[], pl08_dm_03[], pl08_dm_03_loop[], pl08_dm_04[], pl08_dm_04_loop[], pl08_dm_05[],
	pl08_dm_05_loop[], pl08_dm_06[], pl08_dm_06_loop[], pl08_dm_07[], pl08_dm_08[], pl08_dm_09[], pl08_dm_34[],
	pl08_dm_19[], pl08_dm_19_loop[], pl08_dm_20[], pl08_dm_21[], pl08_dm_22[], pl08_dm_27[], pl08_dm_32[],
	pl08_dm_33[], pl08_dm_33_loop[], pl08_nml_52[], pl08_dm_44[], pl08_dm_35[], pl08_dm_45[], pl08_dm_23[],
	pl08_dm_23_loop[], pl08_dm_36[], pl08_dm_37[], pl08_dm_39[], pl08_dm_41[], pl08_dm_42[], pl08_dm_46[],
	pl08_dm_24[], pl08_dm_24_loop[], pl08_dm_26[], pl08_dm_25[], pl08_dm_25_loop[], pl08_dm_47[],
	pl08_grp07_00[], pl08_grp07_02[], pl08_grp07_03[], pl08_grp07_03_loop[], pl08_dm_48[], pl08_grp07_04[],
	pl08_grp07_05[], pl08_grp07_05_loop[], pl08_atck_00[], pl08_unused_00[], pl08_grp07_06[], pl08_atck_02[],
	pl08_grp07_08[], pl08_unused_01[], pl08_atck_04[], pl08_atck_06[], pl08_unused_02[], pl08_grp07_30[],
	pl08_atck_08[], pl08_atck_10[], pl08_grp07_12[], pl08_grp07_13[], pl08_atck_31[], pl08_grp07_14[],
	pl08_atck_30[], pl08_grp07_15[], pl08_atck_12[], pl08_atck_13[], pl08_grp07_16[], pl08_grp07_17[],
	pl08_atck_14[], pl08_atck_15[], pl08_grp07_18[], pl08_grp07_19[], pl08_unused_03[], pl08_grp07_26[],
	pl08_atck_16[], pl08_grp07_20[], pl08_atck_17[], pl08_grp07_27[], pl08_grp07_21[], pl08_atck_18[],
	pl08_grp07_22[], pl08_grp07_22_loop[], pl08_grp07_28[], pl08_atck_19[], pl08_grp07_23[], pl08_atck_20[],
	pl08_unused_04[], pl08_atck_21[], pl08_atck_27[], pl08_unused_05[], pl08_atck_22[], pl08_unused_06[],
	pl08_atck_23[], pl08_atck_32[], pl08_atck_34[], pl08_nml_71[], pl08_nml_72[], pl08_nml_39[],
	pl08_nml_39_loop[], pl08_nml_40[], pl08_nml_54[], pl08_nml_55[], pl08_nml_56[], pl08_unk_04_02[],
	pl08_own_48[], pl08_own_48_loop[], pl08_own_49[], pl08_own_49_loop[], pl08_own_51[], pl08_own_51_loop[],
	pl08_own_50[], pl08_own_45[], pl08_own_45_loop[], pl08_own_46[], pl08_own_47[], pl08_own_58[],
	pl08_own_58_loop[], pl08_own_08[], pl08_own_09[], pl08_own_10[], pl08_own_01[], pl08_own_02[],
	pl08_own_03[], pl08_own_40[], pl08_own_41[], pl08_own_42[], pl08_own_43[], pl08_own_11[],
	pl08_own_11_loop[], pl08_own_61[], pl08_own_60[], pl08_own_60_loop[], pl08_own_04[], pl08_own_04_loop[],
	pl08_own_05[], pl08_own_05_loop[], pl08_own_12[], pl08_own_12_loop[], pl08_own_13[], pl08_own_13_loop[],
	pl08_own_14[], pl08_own_15[], pl08_own_16[], pl08_own_19[], pl08_own_19_loop[], pl08_own_17[],
	pl08_own_18[], pl08_own_59[], pl08_own_38[], pl08_own_39[], pl08_own_54[], pl08_own_54_loop[],
	pl08_own_55[], pl08_own_56[], pl08_own_57[], pl08_own_26[], pl08_own_26_loop[], pl08_own_27[],
	pl08_own_27_loop[], pl08_own_28[], pl08_own_28_loop[], pl08_own_29[], pl08_own_30[], pl08_own_31[],
	pl08_own_20[], pl08_own_21[], pl08_own_22[], pl08_own_23[], pl08_own_37[], pl08_own_24[], pl08_own_36[],
	pl08_own_25[], pl08_own_35[], pl08_own_52[], pl08_own_32[], pl08_own_33[], pl08_own_34[], pl08_ef_00[],
	pl08_ef_01[], pl08_ef_02[], pl08_ef_03[], pl08_ef_04[], pl08_ef_05[], pl08_ef_06[], pl08_ef_07[],
	pl08_ef_08[], pl08_ef_09[], pl08_ef_10[], pl08_ef_11[], pl08_shot_00[], pl08_shot_01[], pl08_shot_02[],
	pl08_shot_03[], pl08_shot_04[], pl08_unk_10_00_00[], pl08_unk_10_00_01[], pl08_unk_10_00_02[],
	pl08_unk_10_00_03[], pl08_unk_10_00_04[], pl08_unk_10_00_05[], pl08_unk_10_00_06[], pl08_unk_10_00_07[],
	pl08_unk_10_00_08[], pl08_unk_10_00_09[], pl08_unk_10_00_10[], pl08_unk_10_00_11[], pl08_unk_10_00_12[],
	pl08_unk_10_00_13[], pl08_unk_10_00_14[], pl08_unk_10_00_15[], pl08_unk_10_00_16[], pl08_unk_10_00_17[],
	pl08_unk_10_00_18[], pl08_unk_10_00_19[], pl08_unk_10_00_20[], pl08_unk_10_00_21[], pl08_unk_10_00_22[],
	pl08_unk_10_00_23[], pl08_unk_10_00_24[], pl08_unk_10_00_25[], pl08_unk_10_00_26[], pl08_unk_10_00_27[],
	pl08_unk_10_00_28[], pl08_unk_10_00_29[], pl08_unk_10_00_30[], pl08_unk_10_00_31[], pl08_unk_10_00_32[],
	pl08_unk_10_00_33[], pl08_unk_10_00_34[], pl08_unk_10_00_35[], pl08_unk_10_00_36[], pl08_unk_10_00_37[],
	pl08_unk_10_00_38[], pl08_unk_10_00_39[], pl08_unk_10_00_40[], pl08_unk_10_00_41[], pl08_unk_10_00_42[],
	pl08_unk_10_00_43[], pl08_unk_10_00_44[], pl08_unk_10_00_45[], pl08_unk_10_00_46[], pl08_unk_10_00_47[],
	pl08_unk_10_00_48[], pl08_unk_10_00_49[], pl08_unk_10_00_50[], pl08_unk_10_00_51[], pl08_unk_10_00_52[],
	pl08_unk_10_00_53[], pl08_unk_10_00_54[], pl08_unk_10_00_55[], pl08_unk_10_00_56[], pl08_unk_10_00_57[],
	pl08_unk_10_00_58[], pl08_unk_10_00_59[], pl08_unk_10_00_60[], pl08_unk_10_00_61[], pl08_unk_10_00_62[],
	pl08_unk_10_00_63[], pl08_unk_10_00_64[], pl08_unk_10_00_65[], pl08_unk_10_00_66[], pl08_unk_10_00_67[],
	pl08_unk_10_00_68[], pl08_unk_10_00_69[], pl08_unk_10_00_70[], pl08_unk_10_00_71[], pl08_unk_10_00_72[],
	pl08_unk_10_00_73[], pl08_unk_10_00_74[], pl08_unk_10_00_75[], pl08_unk_10_00_76[], pl08_unk_10_00_77[],
	pl08_unk_10_00_78[], pl08_unk_10_00_79[], pl08_unk_10_00_80[], pl08_unk_10_00_81[], pl08_unk_10_00_82[],
	pl08_unk_10_00_83[], pl08_unk_10_00_84[], pl08_unk_10_00_85[], pl08_unk_10_00_86[], pl08_unk_10_00_87[],
	pl08_unk_10_00_88[], pl08_unk_10_00_89[], pl08_unk_10_00_90[], pl08_unk_10_00_91[], pl08_unk_10_00_92[],
	pl08_unk_10_00_93[], pl08_unk_10_00_94[], pl08_unk_10_00_95[], pl08_unk_10_00_96[], pl08_unk_10_00_97[],
	pl08_unk_10_00_98[], pl08_unk_10_00_99[], pl08_unk_10_00_100[], pl08_unk_10_00_101[], pl08_unk_10_00_102[],
	pl08_unk_10_00_103[], pl08_unk_10_00_104[], pl08_unk_10_00_105[], pl08_unk_10_00_106[],
	pl08_unk_10_00_107[], pl08_unk_10_00_108[], pl08_unk_10_00_109[], pl08_unk_10_00_110[],
	pl08_unk_10_00_111[], pl08_unk_10_00_112[], pl08_unk_10_00_113[], pl08_unk_10_00_114[],
	pl08_unk_10_00_115[], pl08_unk_10_00_116[], pl08_unk_10_00_117[], pl08_unk_10_00_118[],
	pl08_unk_10_00_119[], pl08_unk_10_00_120[], pl08_unk_10_00_121[], pl08_unk_10_00_122[],
	pl08_unk_10_00_123[], pl08_unk_10_00_124[], pl08_unk_10_00_125[], pl08_unk_10_00_126[],
	pl08_unk_10_00_127[], pl08_unk_10_00_128[], pl08_unk_10_00_129[], pl08_unk_10_00_130[],
	pl08_unk_10_00_131[], pl08_unk_10_00_132[], pl08_unk_10_00_133[], pl08_unk_10_00_134[],
	pl08_unk_10_00_135[], pl08_unk_10_00_136[], pl08_unk_10_00_137[], pl08_unk_10_00_138[],
	pl08_unk_10_00_139[], pl08_unk_10_00_140[], pl08_unk_10_00_141[], pl08_unk_10_00_142[],
	pl08_unk_10_00_143[], pl08_unk_10_00_144[], pl08_unk_10_00_145[], pl08_unk_10_00_146[],
	pl08_unk_10_00_147[], pl08_unk_10_00_148[], pl08_unk_10_00_149[], pl08_unk_10_00_150[],
	pl08_unk_10_00_151[], pl08_unk_10_00_152[], pl08_unk_10_00_153[], pl08_unk_10_00_154[],
	pl08_unk_10_00_155[], pl08_unk_10_00_156[], pl08_unk_10_00_157[], pl08_unk_10_00_158[],
	pl08_unk_10_00_159[], pl08_unk_10_00_160[], pl08_unk_10_00_161[], pl08_unk_10_00_162[],
	pl08_unk_10_00_163[], pl08_unk_10_00_164[], pl08_unk_10_00_165[], pl08_unk_10_00_166[],
	pl08_unk_10_00_167[], pl08_unk_10_00_168[], pl08_unk_10_00_169[], pl08_unk_10_00_170[],
	pl08_unk_10_00_171[], pl08_unk_10_00_172[], pl08_unk_10_00_173[], pl08_unk_10_00_174[],
	pl08_unk_10_00_175[], pl08_unk_10_00_176[], pl08_unk_10_00_177[], pl08_unk_10_00_178[],
	pl08_unk_10_00_179[], pl08_unk_10_00_180[], pl08_unk_10_00_181[], pl08_unk_10_00_182[],
	pl08_unk_10_00_183[], pl08_unk_10_00_184[], pl08_unk_10_00_185[], pl08_unk_10_00_186[],
	pl08_unk_10_00_187[], pl08_unk_10_00_188[], pl08_unk_10_00_189[], pl08_unk_10_00_190[],
	pl08_unk_10_00_191[], pl08_unk_10_00_192[], pl08_unk_10_00_193[], pl08_unk_10_00_194[],
	pl08_unk_10_00_195[], pl08_unk_10_00_196[], pl08_unk_10_00_197[], pl08_unk_10_00_198[],
	pl08_unk_10_00_199[], pl08_unk_10_00_200[], pl08_unk_10_00_201[], pl08_unk_10_00_202[],
	pl08_unk_10_00_203[], pl08_unk_10_00_204[], pl08_unk_10_00_205[], pl08_unk_10_00_206[],
	pl08_unk_10_00_207[], pl08_unk_10_00_208[], pl08_unk_10_00_209[], pl08_unk_10_00_210[],
	pl08_unk_10_00_211[], pl08_unk_10_00_212[], pl08_unk_10_00_213[], pl08_unk_10_00_214[],
	pl08_unk_10_00_215[], pl08_unk_10_00_216[], pl08_unk_10_00_217[], pl08_unk_10_00_218[],
	pl08_unk_10_00_219[], pl08_unk_10_00_220[], pl08_unk_10_00_221[], pl08_unk_10_00_222[],
	pl08_unk_10_00_223[], pl08_unk_10_00_224[], pl08_unk_10_00_225[], pl08_unk_10_00_226[],
	pl08_unk_10_00_227[], pl08_unk_10_00_228[], pl08_unk_10_00_229[], pl08_unk_10_00_230[],
	pl08_unk_10_00_231[], pl08_unk_10_00_232[], pl08_unk_10_00_233[], pl08_unk_10_00_234[],
	pl08_unk_10_00_235[], pl08_unk_10_00_236[], pl08_unk_10_00_237[], pl08_unk_10_00_238[],
	pl08_unk_10_00_239[], pl08_unk_10_00_240[], pl08_unk_10_00_241[], pl08_unk_10_00_242[],
	pl08_unk_10_00_243[], pl08_unk_10_00_244[], pl08_unk_10_00_245[], pl08_unk_10_00_246[],
	pl08_unk_10_00_247[], pl08_unk_10_00_248[], pl08_unk_10_00_249[], pl08_unk_10_00_250[],
	pl08_unk_10_00_251[], pl08_unk_10_00_252[], pl08_unk_10_00_253[], pl08_unk_10_00_254[],
	pl08_unk_10_00_255[], pl08_unk_10_00_256[], pl08_unk_10_00_257[], pl08_unk_10_00_258[],
	pl08_unk_10_00_259[], pl08_unk_10_00_260[], pl08_unk_10_00_261[], pl08_unk_10_00_262[],
	pl08_unk_10_00_263[], pl08_unk_10_00_264[], pl08_unk_10_00_265[], pl08_unk_10_00_266[],
	pl08_unk_10_00_267[], pl08_unk_10_00_268[], pl08_unk_10_00_269[], pl08_unk_10_00_270[],
	pl08_unk_10_00_271[], pl08_unk_10_00_272[], pl08_unk_10_00_273[], pl08_unk_10_00_274[],
	pl08_unk_10_00_275[], pl08_unk_10_00_276[], pl08_unk_10_00_277[], pl08_unk_10_00_278[],
	pl08_unk_10_00_279[], pl08_unk_10_00_280[], pl08_unk_10_00_281[], pl08_unk_10_00_282[],
	pl08_unk_10_00_283[], pl08_unk_10_00_284[], pl08_unk_10_00_285[], pl08_unk_10_00_286[],
	pl08_unk_10_00_287[], pl08_unk_10_00_288[], pl08_unk_10_00_289[], pl08_unk_10_00_290[],
	pl08_unk_10_00_291[], pl08_unk_10_00_292[], pl08_unk_10_00_293[], pl08_unk_10_00_294[],
	pl08_unk_10_00_295[], pl08_unk_10_00_296[], pl08_unk_10_00_297[], pl08_unk_10_00_298[],
	pl08_unk_10_00_299[], pl08_unk_10_00_300[], pl08_unk_10_00_301[], pl08_unk_10_00_302[],
	pl08_unk_10_00_303[], pl08_unk_10_00_304[], pl08_unk_10_00_305[], pl08_unk_10_00_306[],
	pl08_unk_10_00_307[], pl08_unk_10_00_308[], pl08_unk_10_00_309[], pl08_unk_10_00_310[],
	pl08_unk_10_00_311[], pl08_unk_10_00_312[], pl08_unk_10_00_313[], pl08_unk_10_00_314[],
	pl08_unk_10_00_315[], pl08_unk_10_00_316[], pl08_unk_10_00_317[], pl08_unk_10_00_318[],
	pl08_unk_10_00_319[], pl08_unk_10_00_320[], pl08_unk_10_00_321[], pl08_unk_10_00_322[],
	pl08_unk_10_00_323[], pl08_unk_10_00_324[], pl08_unk_10_00_325[], pl08_unk_10_00_326[],
	pl08_unk_10_00_327[], pl08_unk_10_00_328[], pl08_unk_10_00_329[], pl08_unk_10_00_330[],
	pl08_unk_10_00_331[], pl08_unk_10_00_332[], pl08_unk_10_00_333[], pl08_unk_10_00_334[],
	pl08_unk_10_00_335[], pl08_unk_10_00_336[], pl08_unk_10_00_337[], pl08_unk_10_00_338[],
	pl08_unk_10_00_339[], pl08_unk_10_00_340[], pl08_unk_10_00_341[], pl08_unk_10_00_342[],
	pl08_unk_10_00_343[], pl08_unk_10_00_344[], pl08_unk_10_00_345[], pl08_unk_10_00_346[],
	pl08_unk_10_00_347[], pl08_unk_10_00_348[], pl08_unk_10_00_349[], pl08_unk_10_00_350[],
	pl08_unk_10_00_351[], pl08_unk_10_00_352[], pl08_unk_10_00_353[], pl08_unk_10_00_354[],
	pl08_unk_10_00_355[], pl08_unk_10_00_356[], pl08_unk_10_00_357[], pl08_unk_10_00_358[],
	pl08_unk_10_00_359[], pl08_unk_10_00_360[], pl08_unk_10_00_361[], pl08_unk_10_00_362[],
	pl08_unk_10_00_363[], pl08_unk_10_00_364[], pl08_unk_10_00_365[], pl08_unk_10_00_366[],
	pl08_unk_10_00_367[], pl08_unk_10_00_368[], pl08_unk_10_00_369[], pl08_unk_10_00_370[],
	pl08_unk_10_00_371[], pl08_unk_10_00_372[], pl08_unk_10_00_373[], pl08_unk_10_00_374[],
	pl08_unk_10_00_375[], pl08_unk_10_00_376[], pl08_unk_10_00_377[], pl08_unk_10_00_378[],
	pl08_unk_10_00_379[], pl08_unk_10_00_380[], pl08_unk_10_00_381[], pl08_unk_10_00_382[],
	pl08_unk_10_00_383[], pl08_unk_10_00_384[], pl08_unk_10_00_385[], pl08_unk_10_00_386[],
	pl08_unk_10_00_387[], pl08_unk_10_00_388[], pl08_unk_10_00_389[], pl08_unk_10_00_390[],
	pl08_unk_10_00_391[], pl08_unk_10_00_392[], pl08_unk_10_00_393[], pl08_unk_10_00_394[],
	pl08_unk_10_00_395[], pl08_unk_10_00_396[], pl08_unk_10_00_397[], pl08_unk_10_00_398[],
	pl08_unk_10_00_399[], pl08_unk_10_00_400[], pl08_unk_10_00_401[], pl08_unk_10_00_402[],
	pl08_unk_10_00_403[], pl08_unk_10_00_404[], pl08_unk_10_00_405[], pl08_unk_10_00_406[],
	pl08_unk_10_00_407[], pl08_unk_10_00_408[], pl08_unk_10_00_409[], pl08_unk_10_00_410[],
	pl08_unk_10_00_411[], pl08_unk_10_00_412[], pl08_unk_10_00_413[], pl08_unk_10_00_414[],
	pl08_unk_10_00_415[], pl08_unk_10_00_416[], pl08_unk_10_00_417[], pl08_unk_10_00_418[],
	pl08_unk_10_00_419[], pl08_unk_10_00_420[], pl08_unk_10_00_421[], pl08_unk_10_00_422[],
	pl08_unk_10_00_423[], pl08_unk_10_00_424[], pl08_unk_10_00_425[], pl08_unk_10_00_426[],
	pl08_unk_10_00_427[], pl08_unk_10_00_428[], pl08_unk_10_00_429[], pl08_unk_10_00_430[],
	pl08_unk_10_00_431[], pl08_unk_10_00_432[], pl08_unk_10_00_433[], pl08_unk_10_00_434[],
	pl08_unk_10_00_435[], pl08_unk_10_00_436[], pl08_unk_10_00_437[], pl08_unk_10_00_438[],
	pl08_unk_10_00_439[], pl08_unk_10_00_440[], pl08_unk_10_00_441[], pl08_unk_10_00_442[],
	pl08_unk_10_00_443[], pl08_unk_10_00_444[], pl08_unk_10_00_445[], pl08_unk_10_00_446[],
	pl08_unk_10_00_447[], pl08_unk_10_00_448[], pl08_unk_10_00_449[], pl08_unk_10_00_450[],
	pl08_unk_10_00_451[], pl08_unk_10_00_452[], pl08_unk_10_00_453[], pl08_unk_10_00_454[],
	pl08_unk_10_00_455[], pl08_unk_10_00_456[], pl08_unk_10_00_457[], pl08_unk_10_00_458[],
	pl08_unk_10_00_459[], pl08_unk_10_00_460[], pl08_unk_10_00_461[], pl08_unk_10_00_462[],
	pl08_unk_10_00_463[], pl08_unk_10_00_464[], pl08_unk_10_00_465[], pl08_unk_10_00_466[],
	pl08_unk_10_00_467[], pl08_unk_10_00_468[], pl08_unk_10_00_469[], pl08_unk_10_00_470[],
	pl08_unk_10_00_471[], pl08_unk_10_00_472[], pl08_unk_10_00_473[], pl08_unk_10_00_474[],
	pl08_unk_10_00_475[], pl08_unk_10_00_476[], pl08_unk_10_00_477[], pl08_unk_10_00_478[],
	pl08_unk_10_00_479[], pl08_unk_10_00_480[], pl08_unk_10_00_481[], pl08_unk_10_00_482[],
	pl08_unk_10_00_483[], pl08_unk_10_00_484[], pl08_unk_10_00_485[], pl08_unk_10_00_486[],
	pl08_unk_10_00_487[], pl08_unk_10_00_488[], pl08_unk_10_00_489[], pl08_unk_10_00_490[],
	pl08_unk_10_00_491[], pl08_unk_10_00_492[], pl08_unk_10_00_493[], pl08_unk_10_00_494[],
	pl08_unk_10_00_495[], pl08_unk_10_00_496[], pl08_unk_10_00_497[], pl08_unk_10_00_498[],
	pl08_unk_10_00_499[], pl08_unk_10_01_00[], pl08_unk_10_01_01[], pl08_unk_10_01_02[], pl08_unk_10_01_03[],
	pl08_unk_10_01_04[], pl08_unk_10_01_05[], pl08_unk_10_01_06[], pl08_unk_10_01_07[], pl08_unk_10_01_08[],
	pl08_unk_10_01_09[], pl08_unk_10_01_10[], pl08_unk_10_01_11[], pl08_unk_10_01_12[], pl08_unk_10_01_13[],
	pl08_unk_10_01_14[], pl08_unk_10_01_15[], pl08_unk_10_01_16[], pl08_unk_10_01_17[], pl08_unk_10_01_18[],
	pl08_unk_10_01_19[], pl08_unk_10_01_20[], pl08_unk_10_01_21[], pl08_unk_10_01_22[], pl08_unk_10_01_23[],
	pl08_unk_10_01_24[], pl08_unk_10_01_25[], pl08_unk_10_01_26[], pl08_unk_10_01_27[], pl08_unk_10_01_28[],
	pl08_unk_10_01_29[], pl08_unk_10_01_30[], pl08_unk_10_01_31[], pl08_unk_10_01_32[], pl08_unk_10_01_33[],
	pl08_unk_10_01_34[], pl08_unk_10_01_35[], pl08_unk_10_01_36[], pl08_unk_10_01_37[], pl08_unk_10_01_38[],
	pl08_unk_10_01_39[], pl08_unk_10_01_40[], pl08_unk_10_01_41[], pl08_unk_10_01_42[], pl08_unk_10_01_43[],
	pl08_unk_10_01_44[], pl08_unk_10_01_45[], pl08_unk_10_01_46[], pl08_unk_10_01_47[], pl08_unk_10_01_48[],
	pl08_unk_10_01_49[], pl08_unk_10_01_50[], pl08_unk_10_01_51[], pl08_unk_10_01_52[], pl08_unk_10_01_53[],
	pl08_unk_10_01_54[], pl08_unk_10_01_55[], pl08_unk_10_01_56[], pl08_unk_10_01_57[], pl08_unk_10_01_58[],
	pl08_unk_10_01_59[], pl08_unk_10_01_60[], pl08_unk_10_01_61[], pl08_unk_10_01_62[], pl08_unk_10_01_63[],
	pl08_unk_10_01_64[], pl08_unk_10_01_65[], pl08_unk_10_01_66[], pl08_unk_10_01_67[], pl08_unk_10_01_68[],
	pl08_unk_10_01_69[], pl08_unk_10_01_70[], pl08_unk_10_01_71[], pl08_unk_10_01_72[], pl08_unk_10_01_73[],
	pl08_unk_10_01_74[], pl08_unk_10_01_75[], pl08_unk_10_01_76[], pl08_unk_10_01_77[], pl08_unk_10_01_78[],
	pl08_unk_10_01_79[], pl08_unk_10_01_80[], pl08_unk_10_01_81[], pl08_unk_10_01_82[], pl08_unk_10_01_83[],
	pl08_unk_10_01_84[], pl08_unk_10_01_85[], pl08_unk_10_01_86[], pl08_unk_10_01_87[], pl08_unk_10_01_88[],
	pl08_unk_10_01_89[], pl08_unk_10_01_90[], pl08_unk_10_01_91[], pl08_unk_10_01_92[], pl08_unk_10_01_93[],
	pl08_unk_10_01_94[], pl08_unk_10_01_95[], pl08_unk_10_01_96[], pl08_unk_10_01_97[], pl08_unk_10_01_98[],
	pl08_unk_10_01_99[], pl08_unk_10_01_100[], pl08_unk_10_01_101[], pl08_unk_10_01_102[],
	pl08_unk_10_01_103[], pl08_unk_10_01_104[], pl08_unk_10_01_105[], pl08_unk_10_01_106[],
	pl08_unk_10_01_107[], pl08_unk_10_01_108[], pl08_unk_10_01_109[], pl08_unk_10_01_110[],
	pl08_unk_10_01_111[], pl08_unk_10_01_112[], pl08_unk_10_01_113[], pl08_unk_10_01_114[],
	pl08_unk_10_01_115[], pl08_unk_10_01_116[], pl08_unk_10_01_117[], pl08_unk_10_01_118[],
	pl08_unk_10_01_119[], pl08_unk_10_01_120[], pl08_unk_10_01_121[], pl08_unk_10_01_122[],
	pl08_unk_10_01_123[], pl08_unk_10_01_124[], pl08_unk_10_01_125[], pl08_unk_10_01_126[],
	pl08_unk_10_01_127[], pl08_unk_10_01_128[], pl08_unk_10_01_129[], pl08_unk_10_01_130[],
	pl08_unk_10_01_131[], pl08_unk_10_01_132[], pl08_unk_10_01_133[], pl08_unk_10_01_134[],
	pl08_unk_10_01_135[], pl08_unk_10_01_136[], pl08_unk_10_01_137[], pl08_unk_10_01_138[],
	pl08_unk_10_01_139[], pl08_unk_10_01_140[], pl08_unk_10_01_141[], pl08_unk_10_01_142[],
	pl08_unk_10_01_143[], pl08_unk_10_01_144[], pl08_unk_10_01_145[], pl08_unk_10_01_146[],
	pl08_unk_10_01_147[], pl08_unk_10_01_148[], pl08_unk_10_01_149[], pl08_unk_10_01_150[],
	pl08_unk_10_01_151[], pl08_unk_10_01_152[], pl08_unk_10_01_153[], pl08_unk_10_01_154[],
	pl08_unk_10_01_155[], pl08_unk_10_01_156[], pl08_unk_10_01_157[], pl08_unk_10_01_158[],
	pl08_unk_10_01_159[], pl08_unk_10_01_160[], pl08_unk_10_01_161[], pl08_unk_10_01_162[],
	pl08_unk_10_01_163[], pl08_unk_10_01_164[], pl08_unk_10_01_165[], pl08_unk_10_01_166[],
	pl08_unk_10_01_167[], pl08_unk_10_01_168[], pl08_unk_10_01_169[], pl08_unk_10_01_170[],
	pl08_unk_10_01_171[], pl08_unk_10_01_172[], pl08_unk_10_01_173[], pl08_unk_10_01_174[],
	pl08_unk_10_01_175[], pl08_unk_10_01_176[], pl08_unk_10_01_177[], pl08_unk_10_01_178[],
	pl08_unk_10_01_179[], pl08_unk_10_01_180[], pl08_unk_10_01_181[], pl08_unk_10_01_182[],
	pl08_unk_10_01_183[], pl08_unk_10_01_184[], pl08_unk_10_01_185[], pl08_unk_10_01_186[],
	pl08_unk_10_01_187[], pl08_unk_10_01_188[], pl08_unk_10_01_189[], pl08_unk_10_01_190[],
	pl08_unk_10_01_191[], pl08_unk_10_01_192[], pl08_unk_10_01_193[], pl08_unk_10_01_194[],
	pl08_unk_10_01_195[], pl08_unk_10_01_196[], pl08_unk_10_01_197[], pl08_unk_10_01_198[],
	pl08_unk_10_01_199[], pl08_unk_10_01_200[], pl08_unk_10_01_201[], pl08_unk_10_01_202[],
	pl08_unk_10_01_203[], pl08_unk_10_01_204[], pl08_unk_10_01_205[], pl08_unk_10_01_206[],
	pl08_unk_10_01_207[], pl08_unk_10_01_208[], pl08_unk_10_01_209[], pl08_unk_10_01_210[],
	pl08_unk_10_01_211[], pl08_unk_10_01_212[], pl08_unk_10_01_213[], pl08_unk_10_01_214[],
	pl08_unk_10_01_215[], pl08_unk_10_01_216[], pl08_unk_10_01_217[], pl08_unk_10_01_218[],
	pl08_unk_10_01_219[], pl08_unk_10_01_220[], pl08_unk_10_01_221[], pl08_unk_10_01_222[],
	pl08_unk_10_01_223[], pl08_unk_10_01_224[], pl08_unk_10_01_225[], pl08_unk_10_01_226[],
	pl08_unk_10_01_227[], pl08_unk_10_01_228[], pl08_unk_10_01_229[], pl08_unk_10_01_230[],
	pl08_unk_10_01_231[], pl08_unk_10_01_232[], pl08_unk_10_01_233[], pl08_unk_10_01_234[],
	pl08_unk_10_01_235[], pl08_unk_10_01_236[], pl08_unk_10_01_237[], pl08_unk_10_01_238[],
	pl08_unk_10_01_239[], pl08_unk_10_01_240[], pl08_unk_10_01_241[], pl08_unk_10_01_242[],
	pl08_unk_10_01_243[], pl08_unk_10_01_244[], pl08_unk_10_01_245[], pl08_unk_10_01_246[],
	pl08_unk_10_01_247[], pl08_unk_10_01_248[], pl08_unk_10_01_249[], pl08_unk_10_01_250[],
	pl08_unk_10_01_251[], pl08_unk_10_01_252[], pl08_unk_10_01_253[], pl08_unk_10_01_254[],
	pl08_unk_10_01_255[], pl08_unk_10_01_256[], pl08_unk_10_01_257[], pl08_unk_10_01_258[],
	pl08_unk_10_01_259[], pl08_unk_10_01_260[], pl08_unk_10_01_261[], pl08_unk_10_01_262[],
	pl08_unk_10_01_263[], pl08_unk_10_01_264[], pl08_unk_10_01_265[], pl08_unk_10_01_266[],
	pl08_unk_10_01_267[], pl08_unk_10_01_268[], pl08_unk_10_01_269[], pl08_unk_10_01_270[],
	pl08_unk_10_01_271[], pl08_unk_10_01_272[], pl08_unk_10_01_273[], pl08_unk_10_01_274[],
	pl08_unk_10_01_275[], pl08_unk_10_01_276[], pl08_unk_10_01_277[], pl08_unk_10_01_278[],
	pl08_unk_10_01_279[], pl08_unk_10_01_280[], pl08_unk_10_01_281[], pl08_unk_10_01_282[],
	pl08_unk_10_01_283[], pl08_unk_10_01_284[], pl08_unk_10_01_285[], pl08_unk_10_01_286[],
	pl08_unk_10_01_287[], pl08_unk_10_01_288[], pl08_unk_10_01_289[], pl08_unk_10_01_290[],
	pl08_unk_10_01_291[], pl08_unk_10_01_292[], pl08_unk_10_01_293[], pl08_unk_10_01_294[],
	pl08_unk_10_01_295[], pl08_unk_10_01_296[], pl08_unk_10_01_297[], pl08_unk_10_01_298[],
	pl08_unk_10_01_299[], pl08_unk_10_01_300[], pl08_unk_10_01_301[], pl08_unk_10_01_302[],
	pl08_unk_10_01_303[], pl08_unk_10_01_304[], pl08_unk_10_01_305[], pl08_unk_10_01_306[],
	pl08_unk_10_01_307[], pl08_unk_10_01_308[], pl08_unk_10_01_309[], pl08_unk_10_01_310[],
	pl08_unk_10_01_311[], pl08_unk_10_01_312[], pl08_unk_10_01_313[], pl08_unk_10_01_314[],
	pl08_unk_10_01_315[], pl08_unk_10_01_316[], pl08_unk_10_01_317[], pl08_unk_10_01_318[],
	pl08_unk_10_01_319[], pl08_unk_10_01_320[], pl08_unk_10_01_321[], pl08_unk_10_01_322[],
	pl08_unk_10_01_323[], pl08_unk_10_01_324[], pl08_unk_10_01_325[], pl08_unk_10_01_326[],
	pl08_unk_10_01_327[], pl08_unk_10_01_328[], pl08_unk_10_01_329[], pl08_unk_10_01_330[],
	pl08_unk_10_01_331[], pl08_unk_10_01_332[], pl08_unk_10_01_333[], pl08_unk_10_01_334[],
	pl08_unk_10_01_335[], pl08_unk_10_01_336[], pl08_unk_10_01_337[], pl08_unk_10_01_338[],
	pl08_unk_10_01_339[], pl08_unk_10_01_340[], pl08_unk_10_01_341[], pl08_unk_10_01_342[],
	pl08_unk_10_01_343[], pl08_unk_10_01_344[], pl08_unk_10_01_345[], pl08_unk_10_01_346[],
	pl08_unk_10_01_347[], pl08_unk_10_01_348[], pl08_unk_10_01_349[], pl08_unk_10_01_350[],
	pl08_unk_10_01_351[], pl08_unk_10_01_352[], pl08_unk_10_01_353[], pl08_unk_10_01_354[],
	pl08_unk_10_01_355[], pl08_unk_10_01_356[], pl08_unk_10_01_357[], pl08_unk_10_01_358[],
	pl08_unk_10_01_359[], pl08_unk_10_01_360[], pl08_unk_10_01_361[], pl08_unk_10_01_362[],
	pl08_unk_10_01_363[], pl08_unk_10_01_364[], pl08_unk_10_01_365[], pl08_unk_10_01_366[],
	pl08_unk_10_01_367[], pl08_unk_10_01_368[], pl08_unk_10_01_369[], pl08_unk_10_01_370[],
	pl08_unk_10_01_371[], pl08_unk_10_01_372[], pl08_unk_10_01_373[], pl08_unk_10_01_374[],
	pl08_unk_10_01_375[], pl08_unk_10_01_376[], pl08_unk_10_01_377[], pl08_unk_10_01_378[],
	pl08_unk_10_01_379[], pl08_unk_10_01_380[], pl08_unk_10_01_381[], pl08_unk_10_01_382[],
	pl08_unk_10_01_383[], pl08_unk_10_01_384[], pl08_unk_10_01_385[], pl08_unk_10_01_386[],
	pl08_unk_10_01_387[], pl08_unk_10_01_388[], pl08_unk_10_01_389[], pl08_unk_10_01_390[],
	pl08_unk_10_01_391[], pl08_unk_10_01_392[], pl08_unk_10_01_393[], pl08_unk_10_01_394[],
	pl08_unk_10_01_395[], pl08_unk_10_01_396[], pl08_unk_10_01_397[], pl08_unk_10_01_398[],
	pl08_unk_10_01_399[], pl08_unk_10_01_400[], pl08_unk_10_01_401[], pl08_unk_10_01_402[],
	pl08_unk_10_01_403[], pl08_unk_10_01_404[], pl08_unk_10_01_405[], pl08_unk_10_01_406[],
	pl08_unk_10_01_407[], pl08_unk_10_01_408[], pl08_unk_10_01_409[], pl08_unk_10_01_410[],
	pl08_unk_10_01_411[], pl08_unk_10_01_412[], pl08_unk_10_01_413[], pl08_unk_10_01_414[],
	pl08_unk_10_01_415[], pl08_unk_10_01_416[], pl08_unk_10_01_417[], pl08_unk_10_01_418[],
	pl08_unk_10_01_419[], pl08_unk_10_01_420[], pl08_unk_10_01_421[], pl08_unk_10_01_422[],
	pl08_unk_10_01_423[], pl08_unk_10_01_424[], pl08_unk_10_01_425[], pl08_unk_10_01_426[],
	pl08_unk_10_01_427[], pl08_unk_10_01_428[], pl08_unk_10_01_429[], pl08_unk_10_01_430[],
	pl08_unk_10_01_431[], pl08_unk_10_01_432[], pl08_unk_10_01_433[], pl08_unk_10_01_434[],
	pl08_unk_10_01_435[], pl08_unk_10_01_436[], pl08_unk_10_01_437[], pl08_unk_10_01_438[],
	pl08_unk_10_01_439[], pl08_unk_10_01_440[], pl08_unk_10_01_441[], pl08_unk_10_01_442[],
	pl08_unk_10_01_443[], pl08_unk_10_01_444[], pl08_unk_10_01_445[], pl08_unk_10_01_446[],
	pl08_unk_10_01_447[], pl08_unk_10_01_448[], pl08_unk_10_01_449[], pl08_unk_10_01_450[],
	pl08_unk_10_01_451[], pl08_unk_10_01_452[], pl08_unk_10_01_453[], pl08_unk_10_01_454[],
	pl08_unk_10_01_455[], pl08_unk_10_01_456[], pl08_unk_10_01_457[], pl08_unk_10_01_458[],
	pl08_unk_10_01_459[], pl08_unk_10_01_460[], pl08_unk_10_01_461[], pl08_unk_10_01_462[],
	pl08_unk_10_01_463[], pl08_unk_10_01_464[], pl08_unk_10_01_465[], pl08_unk_10_01_466[],
	pl08_unk_10_01_467[], pl08_unk_10_01_468[], pl08_unk_10_01_469[], pl08_unk_10_01_470[],
	pl08_unk_10_01_471[], pl08_unk_10_01_472[], pl08_unk_10_01_473[], pl08_unk_10_01_474[],
	pl08_unk_10_01_475[], pl08_unk_10_01_476[], pl08_unk_10_01_477[], pl08_unk_10_01_478[],
	pl08_unk_10_01_479[], pl08_unk_10_01_480[], pl08_unk_10_01_481[], pl08_unk_10_01_482[],
	pl08_unk_10_01_483[], pl08_unk_10_01_484[], pl08_unk_10_01_485[];
extern const Sint32 *const pl08_unk_04[], *const pl08_nml_tbl[], *const pl08_atck_tbl[],
	*const pl08_grp07_tbl[], *const pl08_own_tbl[], *const pl08_dm_tbl[], *const pl08_ef_tbl[],
	*const pl08_shot_tbl[], *const pl08_unk_10_00[], *const pl08_unk_10_01[];
extern const Sint32 *const *const pl08_grp_tbl[];
extern const void *const pl08_char_head[], *const pl08_unk_10[];

const void *const pl08_char_head[] = {
	pl08_grp_tbl, pl08_unk_04, pl08_shot_tbl, pl08_ef_tbl,
	pl08_unk_10,
};

const void *const pl08_unk_10[] = {
	pl08_unk_10_00, pl08_unk_10_01,
};

const Sint32 *const pl08_unk_04[] = {
	pl08_nml_54, pl08_nml_56, pl08_unk_04_02, pl08_own_48, pl08_own_51, pl08_own_50,
	pl08_own_12, pl08_own_27, pl08_own_49, pl08_own_39, 0,
};

const Sint32 *const *const pl08_grp_tbl[] = {
	pl08_nml_tbl, pl08_dm_tbl, pl08_own_tbl, pl08_atck_tbl, pl08_nml_tbl, pl08_dm_tbl,
	pl08_own_tbl, pl08_grp07_tbl, pl08_nml_tbl, pl08_dm_tbl, pl08_own_tbl, pl08_atck_tbl,
};

const Sint32 *const pl08_nml_tbl[] = {
	pl08_nml_00, pl08_nml_01, pl08_nml_02, pl08_nml_03, pl08_nml_04, pl08_nml_05,
	pl08_nml_06, pl08_nml_07, pl08_nml_08, pl08_nml_09, pl08_nml_10, pl08_nml_11,
	pl08_nml_12, pl08_nml_13, pl08_nml_14, pl08_nml_15, pl08_nml_16, pl08_nml_17,
	pl08_nml_18, pl08_nml_19, pl08_nml_20, pl08_nml_21, pl08_nml_22, pl08_nml_23,
	pl08_nml_24, pl08_nml_25, pl08_nml_26, pl08_nml_27, pl08_nml_28, pl08_nml_29,
	pl08_nml_30, pl08_nml_31, pl08_nml_32, pl08_nml_33, pl08_nml_34, pl08_nml_35,
	pl08_nml_36, pl08_nml_37, pl08_nml_38, pl08_nml_39, pl08_nml_40, pl08_nml_02,
	pl08_nml_42, pl08_nml_42, pl08_nml_44, pl08_nml_45, pl08_nml_46, pl08_nml_47,
	pl08_nml_48, pl08_nml_44, pl08_nml_00, pl08_nml_51, pl08_nml_52, pl08_nml_52,
	pl08_nml_54, pl08_nml_55, pl08_nml_56, pl08_nml_56, pl08_nml_55, pl08_nml_55,
	pl08_nml_60, pl08_nml_61, pl08_nml_62, pl08_nml_00, pl08_nml_64, pl08_nml_65,
	pl08_nml_66, pl08_nml_67, pl08_nml_68, pl08_nml_69, pl08_nml_70, pl08_nml_71,
	pl08_nml_72, pl08_nml_00, pl08_nml_00, pl08_nml_00, pl08_nml_00, pl08_nml_00,
	pl08_nml_00, pl08_nml_00, pl08_nml_80, pl08_nml_81, pl08_nml_82, 0,
};

const Sint32 *const pl08_atck_tbl[] = {
	pl08_atck_00, pl08_atck_00, pl08_atck_02, pl08_atck_02, pl08_atck_04, pl08_atck_04,
	pl08_atck_06, pl08_atck_06, pl08_atck_08, pl08_atck_08, pl08_atck_10, pl08_atck_10,
	pl08_atck_12, pl08_atck_13, pl08_atck_14, pl08_atck_15, pl08_atck_16, pl08_atck_17,
	pl08_atck_18, pl08_atck_19, pl08_atck_20, pl08_atck_21, pl08_atck_22, pl08_atck_23,
	pl08_atck_18, pl08_atck_19, pl08_atck_20, pl08_atck_27, pl08_atck_22, pl08_atck_23,
	pl08_atck_30, pl08_atck_31, pl08_atck_32, pl08_atck_32, pl08_atck_34, 0,
};

const Sint32 *const pl08_grp07_tbl[] = {
	pl08_grp07_00, pl08_grp07_00, pl08_grp07_02, pl08_grp07_03, pl08_grp07_04, pl08_grp07_05,
	pl08_grp07_06, pl08_grp07_06, pl08_grp07_08, pl08_grp07_08, pl08_atck_04, pl08_atck_04,
	pl08_grp07_12, pl08_grp07_13, pl08_grp07_14, pl08_grp07_15, pl08_grp07_16, pl08_grp07_17,
	pl08_grp07_18, pl08_grp07_19, pl08_grp07_20, pl08_grp07_21, pl08_grp07_22, pl08_grp07_23,
	pl08_grp07_18, pl08_grp07_19, pl08_grp07_26, pl08_grp07_27, pl08_grp07_28, pl08_grp07_23,
	pl08_grp07_30, 0,
};

const Sint32 *const pl08_own_tbl[] = {
	pl08_nml_44, pl08_own_01, pl08_own_02, pl08_own_03, pl08_own_04, pl08_own_05,
	pl08_own_04, pl08_own_07, pl08_own_08, pl08_own_09, pl08_own_10, pl08_own_11,
	pl08_own_12, pl08_own_13, pl08_own_14, pl08_own_15, pl08_own_16, pl08_own_17,
	pl08_own_18, pl08_own_19, pl08_own_20, pl08_own_21, pl08_own_22, pl08_own_23,
	pl08_own_24, pl08_own_25, pl08_own_26, pl08_own_27, pl08_own_28, pl08_own_29,
	pl08_own_30, pl08_own_31, pl08_own_32, pl08_own_33, pl08_own_34, pl08_own_35,
	pl08_own_36, pl08_own_37, pl08_own_38, pl08_own_39, pl08_own_40, pl08_own_41,
	pl08_own_42, pl08_own_43, pl08_own_11, pl08_own_45, pl08_own_46, pl08_own_47,
	pl08_own_48, pl08_own_49, pl08_own_50, pl08_own_51, pl08_own_52, pl08_own_24,
	pl08_own_54, pl08_own_55, pl08_own_56, pl08_own_57, pl08_own_58, pl08_own_59,
	pl08_own_60, pl08_own_61, 0,
};

const Sint32 *const pl08_dm_tbl[] = {
	pl08_dm_00, pl08_dm_01, pl08_dm_02, pl08_dm_03, pl08_dm_04, pl08_dm_05,
	pl08_dm_06, pl08_dm_07, pl08_dm_08, pl08_dm_09, pl08_nml_21, pl08_nml_22,
	pl08_nml_23, pl08_nml_24, pl08_nml_25, pl08_nml_26, pl08_nml_27, pl08_nml_28,
	pl08_nml_29, pl08_dm_19, pl08_dm_20, pl08_dm_21, pl08_dm_22, pl08_dm_23,
	pl08_dm_24, pl08_dm_25, pl08_dm_26, pl08_dm_27, pl08_dm_19, pl08_dm_21,
	pl08_nml_30, pl08_dm_31, pl08_dm_32, pl08_dm_33, pl08_dm_34, pl08_dm_35,
	pl08_dm_36, pl08_dm_37, pl08_dm_37, pl08_dm_39, pl08_dm_39, pl08_dm_41,
	pl08_dm_42, pl08_nml_52, pl08_dm_44, pl08_dm_45, pl08_dm_46, pl08_dm_47,
	pl08_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  catch_se  catch  ef_pos  back  front */

/* nml 0: pl08_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 63:
   blocking_set (63 + no) */
const Sint32 pl08_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     7,          0,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   909,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     7,          0,    0,    0,   910,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(     6,          0,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     7,          0,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   909,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     7,          0,    0,    0,   910,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(     6,          0,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     7,          0,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   909,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     3 ),
	CG_FRAME(     7,          0,    0,    0,   910,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
	CG_FRAME(     6,          0,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     5 ),
	CG_FRAME(     7,          0,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     6 ),
	CG_FRAME(     6,          0,    0,    0,   909,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     7 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   910,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     8 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl08_nml_01[] = {
	CG_FRAME(    54,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
	CG_FRAME(     6,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   223 ),
	CG_FRAME(     6,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   224 ),
	CG_FRAME(     6,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   225 ),
	CG_FRAME(    54, FRAME_LOOP,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
	CG_NEXT( pl08_nml_01 ),
};

/* nml 2: pl_mv021, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl08_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,   917,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     9 ),
	CG_FRAME(     4,          0,    0,    0,   918,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    10 ),
	CG_FRAME(     3,          0,    0,    0,   919,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    11 ),
	CG_FRAME(     4,          0,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(     8,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    14 ),
	CG_FRAME(     8,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    13 ),
	CG_FRAME(     4,          0,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    12 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   919,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    11 ),
	CG_NEXT( pl08_nml_02 ),
};

/* nml 3: pl_mv021, pl_walk_set */
const Sint32 pl08_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,   923,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    15 ),
	CG_FRAME(     4,          0,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    16 ),
	CG_FRAME(     3,          0,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_FRAME(     4,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    18 ),
	CG_FRAME(     8,          0,    0,    0,   927,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    19 ),
	CG_FRAME(     4,          0,    0,    0,   928,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    20 ),
	CG_FRAME(     8,          0,    0,    0,   927,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    19 ),
	CG_FRAME(     4,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    18 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    17 ),
	CG_NEXT( pl08_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl08_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

const Sint32 pl08_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   915,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
};

const Sint32 pl08_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl08_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   911,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   218 ),
};

const Sint32 pl08_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
};

const Sint32 pl08_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   913,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   220 ),
	CG_FRAME(     2,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

/* nml 10: pl_turn_set */
const Sint32 pl08_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   951,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   210 ),
};

const Sint32 pl08_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   952,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   211 ),
};

const Sint32 pl08_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   953,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   212 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   953,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   212 ),
};

/* nml 13: pl_turn_set */
const Sint32 pl08_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   954,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   213 ),
};

const Sint32 pl08_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   955,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   214 ),
};

const Sint32 pl08_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   956,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   215 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   956,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   215 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl08_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   929,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   929,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

/* nml 17: pl_mv031, pl_mv033, pl_mv034, pl_mv036, pl_dm22, pl_land_set */
const Sint32 pl08_nml_17[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   939,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_nml_17 ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl08_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   930,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    22 ),
	CG_FRAME(     2,          0,    0,    0,   931,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    23 ),
	CG_FRAME(     2,          0,    0,    0,   932,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    24 ),
	CG_FRAME(     7,          0,    0,    0,   933,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    25 ),
	CG_FRAME(     7,          0,    0,    0,   934,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    25 ),
	CG_FRAME(     2,          0,    0,    0,   935,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    24 ),
	CG_FRAME(     2,          0,    0,    0,   936,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    23 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl08_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   937,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   938,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl08_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   940,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     5,          0,    0,    0,   941,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    54 ),
	CG_FRAME(     4,          0,    0,    0,   942,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    55 ),
	CG_FRAME(     5,          0,    0,    0,   943,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    56 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   944,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    57 ),
	CG_NEXT( pl08_nml_51 ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl08_nml_20[] = {
	CG_FRAME(    10,          0,    0,    0,   945,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     5,          0,    0,    0,   946,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    59 ),
	CG_FRAME(     4,          0,    0,    0,   947,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    60 ),
	CG_FRAME(     5,          0,    0,    0,   948,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    61 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   949,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    62 ),
	CG_NEXT( pl08_nml_51 ),
};

/* nml 60: pl_delta_set */
const Sint32 pl08_nml_60[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,  1333,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   130 ),
};

/* own 7: kabe_jmp2 */
const Sint32 pl08_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,  1333,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   130 ),
	CG_FRAME(     2,          0,    0,    0,  1334,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   131 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1335,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   132 ),
};

/* nml 62: pl_mv0C0 */
const Sint32 pl08_nml_62[] = {
	CG_FRAME(     2,          0,    0,    0,   959,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    78 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     2,          0,    0,    0,  1018,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1021,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     2,          0,    0,    0,  1020,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     2,          0,    0,    0,  1018,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
	CG_FRAME(     2,          0,    0,    1,   915,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
	CG_FRAME(     2,          0,    0,    1,   916,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
};

const Sint32 pl08_nml_62_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   916,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
	CG_NEXT( pl08_nml_62_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl08_nml_32[] = {
	CG_FRAME(     1,          0,    0,    1,   978,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   126 ),
	CG_FRAME(     1,          0,    0,    1,   979,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   127 ),
	CG_FRAME(     4,          0,    0,    0,   980,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   128 ),
	CG_FRAME(     4,          0,    0,    0,   981,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   129 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   982,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   130 ),
};

/* nml 34: rate_dash2 */
const Sint32 pl08_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   983,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   131 ),
	CG_FRAME(     4,          0,    0,    0,   984,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   132 ),
	CG_FRAME(     4,          0,    0,    0,   985,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   133 ),
	CG_FRAME(     4,          0,    0,    0,   986,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   134 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   987,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   135 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 37: read1b, read1c, rate_run0 */
const Sint32 pl08_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   988,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   136 ),
	CG_FRAME(     4,          0,    0,    0,   989,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   137 ),
	CG_FRAME(     3,          0,    0,    0,   990, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   138 ),
	CG_FRAME(     5,          0,    0,    0,   991,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   139 ),
	CG_FRAME(     4,          0,    0,    0,   992,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   140 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   993, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   141 ),
	CG_NEXT( pl08_nml_37 ),
};

/* nml 38: rate_run1 */
const Sint32 pl08_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     2,          0,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   222 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl08_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     5,          0,    0,    0,  1298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     5,          0,    0,    0,  1299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1302,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1303,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
};

/* nml 35: rate_dash2 */
const Sint32 pl08_nml_35[] = {
	CG_FRAME(     4,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,          0,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl08_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   968,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,    64 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl08_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   969,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,    65 ),
	CG_NEXT( pl08_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl08_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   969,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,    65 ),
	CG_FRAME(     8,          0,    0,    0,   968,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,    64 ),
};

const Sint32 pl08_nml_23_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   968,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,    64 ),
	CG_NEXT( pl08_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl08_nml_24[] = {
	CG_FRAME(     8,          0,    0,    1,   973,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,    66 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl08_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   974,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_NEXT( pl08_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl08_nml_26[] = {
	CG_FRAME(     8,          0,    0,    1,   974,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(     8,          0,    0,    1,   973,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,    66 ),
};

const Sint32 pl08_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   973,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,    66 ),
	CG_NEXT( pl08_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl08_nml_27[] = {
	CG_FRAME(     8,          0,    0,    2,  1125,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,    68 ),
};

const Sint32 pl08_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    2,  1126,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,    69 ),
	CG_NEXT( pl08_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl08_nml_29[] = {
	CG_FRAME(    12,          0,    0,    2,  1126,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,    69 ),
	CG_FRAME(     8,          0,    0,    2,  1125,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,    68 ),
	CG_FRAME(    -1,  FRAME_END,    0,    2,  1125,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,    68 ),
};

const Sint32 pl08_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,  1170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     8 ),
	CG_FRAME(    12,          0,    0,    0,  1171,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     9 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     8 ),
};

const Sint32 pl08_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,  1172,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    10 ),
	CG_FRAME(    12,          0,    0,    0,  1173,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    11 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1172,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    10 ),
};

const Sint32 pl08_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,  1125,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    68 ),
	CG_FRAME(    12,          0,    0,    0,  1126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    69 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1125,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    68 ),
};

/* nml 69: max_start_set */
const Sint32 pl08_nml_69[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     3,          0,    0,    0,  1011,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
	CG_FRAME(     2,          0,    0,    1,  1012,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   188 ),
	CG_FRAME(     2,          0,    0,    0,  1013,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   189 ),
	CG_FRAME(     2,          0,    0,    0,  1014,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1015,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   191 ),
	CG_FRAME(     2,          0,    0,    0,  1016,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   192 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1017,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   193 ),
};

/* nml 70: pl_mv112 */
const Sint32 pl08_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 67: pl_mv0F0 */
const Sint32 pl08_nml_67[] = {
	CG_FRAME(     2,          0,    0,    0,  1010,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     3,          0,    0,    0,  1011,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
};

const Sint32 pl08_nml_67_loop[] = {
	CG_FRAME(     4,          0,    0,    1,  1012,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   188 ),
	CG_FRAME(     4,          0,    0,    1,  1013,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   189 ),
	CG_FRAME(     4,          0,    0,    1,  1014,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   190 ),
	CG_FRAME(     4,          0,    0,    1,  1015,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   191 ),
	CG_FRAME(     4,          0,    0,    1,  1016,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   192 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,  1017,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   193 ),
	CG_NEXT( pl08_nml_67_loop ),
};

/* nml 68: pl_mv0F0 */
const Sint32 pl08_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,  1305,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(    50,          0,    0,    1,  1305,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1305,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

/* nml 61: pl_escape_set */
const Sint32 pl08_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,  1174,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    12 ),
	CG_FRAME(     3,          0,    0,    0,  1175,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    13 ),
	CG_FRAME(    13,          0,    0,    1,  1176,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    14 ),
	CG_FRAME(     3,          0,    0,    0,  1177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    15 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    16 ),
};

/* nml 30: pl_mv130, pl_escape_set */
const Sint32 pl08_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,  1022,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   142 ),
	CG_FRAME(     4,          0,    0,    0,  1023,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1024,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   144 ),
	CG_FRAME(     4,          0,    0,    1,  1025,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   145 ),
	CG_FRAME(     4,          0,    0,    0,  1026,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   146 ),
	CG_FRAME(     4,          0,    0,    0,  1027,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   147 ),
	CG_FRAME(     4,          0,    0,    0,  1028,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   148 ),
	CG_FRAME(     4,          0,    0,    0,  1029,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   149 ),
	CG_FRAME(     1,          0,    0,    1,  1030,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   150 ),
	CG_FRAME(     1,          0,    0,    1,  1031,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   151 ),
	CG_FRAME(     1,          0,    0,    1,  1032,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   152 ),
};

const Sint32 pl08_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,  1033,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   153 ),
	CG_NEXT( pl08_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl08_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1020,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,  1019,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_NEXT( pl08_dm_31 ),
};

const Sint32 pl08_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1020,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,  1019,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_NEXT( pl08_nml_31 ),
};

/* nml 36: ty00_app00 */
const Sint32 pl08_nml_36[] = {
	CG_FRAME(     2,          0,    0,    0,  1104,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     5 ),
	CG_FRAME(    32,          0,    0,    0,  1104, 0x3012,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     5 ),
	CG_FRAME(     3,          0,    0,    0,  1105,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     6 ),
	CG_FRAME(     3,          0,    0,    0,  1106,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     7 ),
	CG_FRAME(     3,          0,    0,    1,  1107, 0x1026,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     8 ),
	CG_FRAME(     3,          0,    0,    0,  1108,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     9 ),
	CG_FRAME(     3,          0,    0,    0,  1109,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    10 ),
	CG_FRAME(     3,          0,    0,    0,  1110,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    68 ),
	CG_FRAME(     3,          0,    0,    0,  1111,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    69 ),
	CG_FRAME(     3,          0,    0,    0,  1112,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    70 ),
	CG_FRAME(     3,          0,    0,    0,  1113,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    71 ),
	CG_FRAME(     3,          0,    0,    0,  1114,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    72 ),
	CG_FRAME(     3,          0,    0,    0,  1109,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    10 ),
	CG_FRAME(     3,          0,    0,    0,  1110,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    68 ),
	CG_FRAME(     3,          0,    0,    0,  1111,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    69 ),
	CG_FRAME(     3,          0,    0,    0,  1112,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    70 ),
	CG_FRAME(     3,          0,    0,    0,  1113,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    71 ),
	CG_FRAME(     3,          0,    0,    0,  1114,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    72 ),
	CG_FRAME(     3,          0,    0,    0,  1109,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    10 ),
	CG_FRAME(     3,          0,    0,    0,  1110,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    68 ),
	CG_FRAME(     3,          0,    0,    0,  1111,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    69 ),
	CG_FRAME(     3,          0,    0,    0,  1112,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    70 ),
	CG_FRAME(     3,          0,    0,    0,  1113,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    71 ),
	CG_FRAME(     3,          0,    0,    0,  1114,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    72 ),
	CG_FRAME(     3,          0,    0,    0,  1115,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    73 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   910,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     4 ),
};

/* nml 80: type01_app */
const Sint32 pl08_nml_80[] = {
	CG_FRAME(     2,          0,    0,    0,  1130,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   207 ),
	CG_FRAME(     2,          0,    0,    0,  1131,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   208 ),
	CG_FRAME(     3,          0,    0,    0,  1132,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   209 ),
	CG_FRAME(     3,          0,    0,    0,  1133,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   210 ),
	CG_FRAME(     4,          0,    0,    0,  1130,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   207 ),
	CG_FRAME(     4,          0,    0,    0,  1131,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   208 ),
	CG_FRAME(     5,          0,    0,    0,  1132,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   209 ),
	CG_FRAME(     5,          0,    0,    0,  1133,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   210 ),
	CG_FRAME(     7,          0,    0,    0,  1134,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   211 ),
	CG_FRAME(     8,          0,    0,    0,  1135,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   212 ),
	CG_FRAME(     7,          0,    0,    0,  1136,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   213 ),
	CG_FRAME(     6,          0,    0,    0,  1137,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   214 ),
	CG_FRAME(     5,          0,    0,    0,  1138,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   215 ),
	CG_FRAME(     5,          0,    0,    0,  1139,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   216 ),
	CG_FRAME(     5,          0,    0,    0,  1140,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   217 ),
	CG_FRAME(     5,          0,    0,    0,  1141,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   218 ),
	CG_FRAME(     5,          0,    0,    0,  1142,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   219 ),
	CG_FRAME(     5,          0,    0,    0,  1143,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   220 ),
	CG_FRAME(    32,          0,    0,    0,  1144,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   221 ),
	CG_FRAME(     8,          0,    0,    0,  1130,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   207 ),
	CG_FRAME(     7,          0,    0,    0,  1131,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   208 ),
	CG_FRAME(     6,          0,    0,    0,  1145,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   248 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1145,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   248 ),
};

/* nml 81: type02_app */
const Sint32 pl08_nml_81[] = {
	CG_FRAME(     3,          0,    0,    0,  1154,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   237 ),
	CG_FRAME(     3,          0,    0,    0,  1155,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   238 ),
	CG_FRAME(     3,          0,    0,    0,  1156,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   239 ),
	CG_FRAME(     3,          0,    0,    0,  1157,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   240 ),
	CG_FRAME(     3,          0,    0,    0,  1154,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   237 ),
	CG_FRAME(     3,          0,    0,    0,  1155,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   238 ),
	CG_FRAME(     3,          0,    0,    0,  1156,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   239 ),
	CG_FRAME(     3,          0,    0,    0,  1157,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   240 ),
	CG_FRAME(     3,          0,    0,    1,  1158,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   241 ),
	CG_FRAME(     3,          0,    0,    0,  1159,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   242 ),
	CG_FRAME(     3,          0,    0,    0,  1160, 0x1020,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   243 ),
	CG_FRAME(     3,          0,    0,    0,  1161,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   244 ),
	CG_FRAME(     3,          0,    0,    0,  1162,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   245 ),
	CG_FRAME(     3,          0,    0,    0,  1163,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   246 ),
	CG_FRAME(     3,          0,    0,    0,  1164,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   247 ),
	CG_FRAME(     3,          0,    0,    0,  1165,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   247 ),
	CG_FRAME(     3,          0,    0,    0,  1166,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   247 ),
	CG_FRAME(     3,          0,    0,    0,  1167,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   247 ),
	CG_FRAME(    16,          0,    0,    0,  1168,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   247 ),
	CG_FRAME(     3,          0,    0,    0,  1169,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   248 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1169,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   248 ),
};

/* nml 82: type03_app */
const Sint32 pl08_nml_82[] = {
	CG_FRAME(     1,          0,    0,    0,  1146,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   249 ),
	CG_FRAME(    32,          0,    0,    0,  1146,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   249 ),
	CG_FRAME(     9,          0,    0,    0,  1147,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   250 ),
	CG_FRAME(     4,          0,    0,    0,  1148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   251 ),
	CG_FRAME(     4,          0,    0,    0,  1149,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   252 ),
	CG_FRAME(     9,          0,    0,    0,  1150,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   253 ),
	CG_FRAME(     4,          0,    0,    0,  1149,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   252 ),
	CG_FRAME(     4,          0,    0,    0,  1148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   251 ),
	CG_FRAME(     9,          0,    0,    0,  1147,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   250 ),
	CG_FRAME(     4,          0,    0,    0,  1148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   251 ),
	CG_FRAME(     4,          0,    0,    0,  1149,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   252 ),
	CG_FRAME(     9,          0,    0,    0,  1150,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   253 ),
	CG_FRAME(     4,          0,    0,    0,  1149,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   252 ),
	CG_FRAME(     4,          0,    0,    0,  1148,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   251 ),
	CG_FRAME(    12,          0,    0,    0,  1147,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   250 ),
	CG_FRAME(     5,          0,    0,    0,  1151,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   254 ),
	CG_FRAME(     4,          0,    0,    0,  1152,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   255 ),
	CG_FRAME(     3,          0,    0,    0,  1153,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1153,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     0 ),
};

/* nml 44: type0_win (44 + type); own 0: pl08_sp00 */
const Sint32 pl08_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,  1055,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   255 ),
	CG_FRAME(    12,          0,    0,    0,  1056, 0x3010,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1057,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     1 ),
	CG_FRAME(     4,          0,    0,    0,  1058, 0x1026,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     2 ),
	CG_FRAME(     4,          0,    0,    0,  1059,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     3 ),
	CG_FRAME(     6,          0,    0,    0,  1060,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     4 ),
	CG_FRAME(     6,          0,    0,    0,  1061,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     4 ),
	CG_FRAME(    50,  FRAME_END,    0,    0,  1062,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,     4 ),
};

const Sint32 pl08_nml_45[] = {
	CG_FRAME(     6,          0,    0,    7,  1116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     1 ),
	CG_FRAME(     6,          0,    0,    8,  1117, 0x1026,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     2 ),
	CG_FRAME(     6,          0,    0,    9,  1118, 0x302f,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     3 ),
	CG_FRAME(     6,          0,    0,   10,  1119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(     6,          0,    0,   11,  1120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(     6,          0,    0,   11,  1121,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(     6,          0,    0,   11,  1122,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(     6,          0,    0,   11,  1123,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(    16,          0,    0,   11,  1124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
	CG_FRAME(    -1,  FRAME_END,    0,   11,  1124,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     4 ),
};

const Sint32 pl08_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   907,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     6,          0,    0,    0,  1055,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   255 ),
	CG_FRAME(     6,          0,    0,    0,  1077,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    23 ),
	CG_FRAME(     6,          0,    0,    0,  1078,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    24 ),
	CG_FRAME(    12,          0,    0,    0,  1079,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    25 ),
	CG_FRAME(     8,          0,    0,    0,  1080,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     8,          0,    0,    0,  1081,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     5,          0,    0,    0,  1082,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     7,          0,    0,    0,  1083,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     4,          0,    0,    0,  1084,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     5,          0,    0,    0,  1085,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     6,          0,    0,    0,  1086,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     6,          0,    0,    0,  1087,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,  1088,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    26 ),
};

/* nml 47: type3_win00 */
const Sint32 pl08_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,  1089,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,          0,    0,    1,  1090, 0x143d,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   160 ),
	CG_FRAME(     4,          0,    0,    0,  1091,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   161 ),
	CG_FRAME(     4,          0,    0,    0,  1092,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   162 ),
	CG_FRAME(     4,          0,    0,    0,  1093,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   163 ),
	CG_FRAME(     4,          0,    0,    0,  1094,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1095,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   164 ),
	CG_FRAME(     4,          0,    0,    1,  1096,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   165 ),
	CG_FRAME(     4,          0,    0,    0,  1097,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   166 ),
	CG_FRAME(     4,          0,    0,    0,  1098,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1099,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1100,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1101,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     6,          0,    0,    0,  1102,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1103, 0x3013,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   168 ),
	CG_FRAME(     6,          0,    0,    0,  1102,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1103,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   168 ),
	CG_FRAME(     6,          0,    0,    0,  1102,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1103,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   168 ),
	CG_FRAME(     6,          0,    0,    0,  1102,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
	CG_FRAME(     4,          0,    0,    0,  1103,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   168 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,  1102,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   167 ),
};

/* nml 48: type4_win */
const Sint32 pl08_nml_48[] = {
	CG_FRAME(     4,          0,    0,    0,  1063,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   223 ),
	CG_FRAME(     4,          0,    0,    0,  1064, 0x3013,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   224 ),
	CG_FRAME(     4,          0,    0,    0,  1065,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   225 ),
	CG_FRAME(     4,          0,    0,    1,  1066,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   226 ),
	CG_FRAME(     4,          0,    0,    0,  1067,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   227 ),
	CG_FRAME(     4,          0,    0,    0,  1068,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   228 ),
	CG_FRAME(     4,          0,    0,    0,  1069,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   229 ),
	CG_FRAME(     4,          0,    0,    0,  1070,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   230 ),
	CG_FRAME(     4,          0,    0,    0,  1071,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   231 ),
	CG_FRAME(     4,          0,    0,    0,  1072,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   232 ),
	CG_FRAME(     4,          0,    0,    0,  1073,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   233 ),
	CG_FRAME(     4,          0,    0,    0,  1074,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   234 ),
	CG_FRAME(     4,          0,    0,    0,  1075,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   235 ),
	CG_FRAME(    16,          0,    0,    0,  1076,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   236 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1076,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   236 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl08_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,  1042,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     5 ),
	CG_FRAME(     8,          0,    0,    0,  1043,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     6 ),
	CG_FRAME(    10,          0,    0,    0,  1044,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     7 ),
	CG_FRAME(     8,          0,    0,    0,  1045,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     7 ),
	CG_FRAME(     6,          0,    0,    0,  1046,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     7 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1047,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,     7 ),
};

const Sint32 pl08_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,  1410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_FRAME(     8,          0,    0,    1,  1411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    28 ),
	CG_FRAME(     8,          0,    0,    2,  1412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    29 ),
	CG_FRAME(     8,          0,    0,    3,  1413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    30 ),
	CG_FRAME(     8,          0,    0,    4,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    31 ),
	CG_FRAME(     8,          0,    0,    5,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    32 ),
	CG_FRAME(     8,          0,    0,    6,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    33 ),
	CG_FRAME(     8,          0,    0,    7,  1417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   243 ),
	CG_FRAME(     8,          0,    0,    8,  1418,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   244 ),
	CG_FRAME(     8,          0,    0,    9,  1440,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   162 ),
	CG_FRAME(     8,          0,    0,   10,  1441,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   163 ),
	CG_FRAME(     8,          0,    0,   11,  1442,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   164 ),
	CG_FRAME(     8,          0,    0,   12,  1443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   165 ),
	CG_FRAME(     8,          0,    0,   13,  1428,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   166 ),
	CG_FRAME(     8,          0,    0,   14,  1429,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   167 ),
	CG_FRAME(     8,          0,    0,   15,  1430,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   168 ),
	CG_FRAME(     8,          0,    0,   16,  1431,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   169 ),
	CG_FRAME(     8,          0,    0,   17,  1432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   170 ),
	CG_FRAME(     8,          0,    0,   18,  1433,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   171 ),
	CG_FRAME(     8,          0,    0,   19,  1434,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   172 ),
	CG_FRAME(     8,          0,    0,   20,  1435,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   173 ),
	CG_FRAME(     8,          0,    0,   21,  1436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   174 ),
	CG_FRAME(     8,          0,    0,   22,  1436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   174 ),
	CG_FRAME(     8,          0,    0,   23,  1436,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   174 ),
	CG_FRAME(     8,          0,    0,   24,  1425,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    45 ),
	CG_FRAME(     8,          0,    0,   25,  1426,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    46 ),
	CG_FRAME(     8,          0,    0,   26,  1427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    47 ),
	CG_FRAME(     8,          0,    0,   27,  1423,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    98 ),
	CG_FRAME(     8,          0,    0,   28,  1424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    99 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,  1424,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    99 ),
	CG_NEXT( pl08_dm_00 ),
};

const Sint32 pl08_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,  1410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_FRAME(     4,          0,    0,    0,  1411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,    28 ),
};

const Sint32 pl08_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_NEXT( pl08_dm_01_loop ),
};

const Sint32 pl08_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,  1411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,    28 ),
	CG_FRAME(     6,          0,    0,    0,  1412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,    29 ),
	CG_FRAME(     4,          0,    0,    0,  1411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,    28 ),
};

const Sint32 pl08_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_NEXT( pl08_dm_02_loop ),
};

/* dm 3: dm_seiou, dm_ranbu */
const Sint32 pl08_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,  1412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,    29 ),
	CG_FRAME(     7,          0,    0,    0,  1413,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,    30 ),
	CG_FRAME(     5,          0,    0,    0,  1412,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,    29 ),
	CG_FRAME(     2,          0,    0,    0,  1411,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,    28 ),
};

const Sint32 pl08_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1410,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_NEXT( pl08_dm_03_loop ),
};

const Sint32 pl08_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,    31 ),
	CG_FRAME(     4,          0,    0,    0,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,    32 ),
};

const Sint32 pl08_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,    31 ),
	CG_NEXT( pl08_dm_04_loop ),
};

const Sint32 pl08_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,    32 ),
	CG_FRAME(     6,          0,    0,    0,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,    33 ),
	CG_FRAME(     4,          0,    0,    0,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,    32 ),
};

const Sint32 pl08_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,    31 ),
	CG_NEXT( pl08_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl08_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,    33 ),
	CG_FRAME(     7,          0,    0,    0,  1417,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,   243 ),
	CG_FRAME(     5,          0,    0,    0,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,    33 ),
	CG_FRAME(     2,          0,    0,    0,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,    32 ),
};

const Sint32 pl08_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,    31 ),
	CG_NEXT( pl08_dm_06_loop ),
};

const Sint32 pl08_dm_07[] = {
	CG_FRAME(     2,          0,    0,    8,  1419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,    34 ),
	CG_FRAME(     4,          0,    0,    9,  1420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,    35 ),
	CG_FRAME(    -1,  FRAME_END,    0,    8,  1419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,    34 ),
};

const Sint32 pl08_dm_08[] = {
	CG_FRAME(     2,          0,    0,    9,  1420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,    35 ),
	CG_FRAME(     6,          0,    0,   10,  1421,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,    36 ),
	CG_FRAME(     4,          0,    0,    9,  1420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,    35 ),
	CG_FRAME(    -1,  FRAME_END,    0,    8,  1419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,    34 ),
};

const Sint32 pl08_dm_09[] = {
	CG_FRAME(     2,          0,    0,   10,  1421,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,    36 ),
	CG_FRAME(     7,          0,    0,   10,  1422,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,    37 ),
	CG_FRAME(     5,          0,    0,   10,  1421,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,    36 ),
	CG_FRAME(     2,          0,    0,    9,  1420,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,    35 ),
	CG_FRAME(    -1,  FRAME_END,    0,    8,  1419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,    34 ),
};

const Sint32 pl08_dm_34[] = {
	CG_FRAME(     8,          0,    0,    7,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,    33 ),
};

const Sint32 pl08_dm_19[] = {
	CG_FRAME(    16,          0,    0,   12,  1429,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    1,   167 ),
};

const Sint32 pl08_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1430,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    1,   168 ),
	CG_NEXT( pl08_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl08_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1433,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    1,   171 ),
	CG_NEXT( pl08_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl08_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1434,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    1,   172 ),
	CG_NEXT( pl08_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl08_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,  1435,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    1,   173 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl08_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,  1436,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    1,   174 ),
	CG_NEXT( pl08_dm_27 ),
};

const Sint32 pl08_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1418,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   244 ),
};

const Sint32 pl08_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,  1416,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,    33 ),
	CG_FRAME(     4,          0,    0,    0,  1440,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    1,   162 ),
	CG_FRAME(     4,          0,    0,    0,  1441,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    1,   163 ),
	CG_FRAME(     4,          0,    0,    0,  1442,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    1,   164 ),
	CG_FRAME(     4,          0,    0,    0,  1443,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    1,   165 ),
	CG_FRAME(     4,          0,    0,    0,  1440,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    1,   162 ),
	CG_FRAME(     4,          0,    0,    0,  1441,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    1,   163 ),
	CG_FRAME(     4,          0,    0,    0,  1442,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    1,   164 ),
	CG_FRAME(     4,          0,    0,    0,  1443,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    1,   165 ),
	CG_FRAME(     4,          0,    0,    0,  1430,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    1,   168 ),
};

const Sint32 pl08_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1431,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    1,   169 ),
	CG_NEXT( pl08_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl08_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   969,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,    65 ),
	CG_FRAME(    12,          0,    0,    0,  1035,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   155 ),
	CG_FRAME(    18,          0,    0,    0,  1034,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   154 ),
	CG_FRAME(    12,          0,    0,    0,  1035,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   155 ),
	CG_FRAME(     8,          0,    0,    0,  1036,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   156 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1037,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   157 ),
};

const Sint32 pl08_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   974,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(    12,          0,    0,    0,  1039,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   159 ),
};

/* dm 35: pl_dm24 */
const Sint32 pl08_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,  1038,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   158 ),
	CG_FRAME(    12,          0,    0,    0,  1039,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   159 ),
	CG_FRAME(     8,          0,    0,    0,  1040,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   160 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,  1041,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   161 ),
};

/* dm 45: pl_dm20 */
const Sint32 pl08_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,  1126,     -1,   3,    0,   5,     0,   0,     3,   0,        0,     0,      0,    0,    69 ),
	CG_FRAME(    12,          0,    0,    0,  1472,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    17 ),
	CG_FRAME(    -1,          0,    0,    0,  1473,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    18 ),
};

const Sint32 pl08_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,  1425,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    45 ),
	CG_FRAME(     4,          0,    0,    0,  1426,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    46 ),
};

const Sint32 pl08_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1427,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    47 ),
	CG_NEXT( pl08_dm_23_loop ),
};

/* dm 36: dm_vec0 */
const Sint32 pl08_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,  1428,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    1,   166 ),
};

/* dm 37: dm_vec1 */
const Sint32 pl08_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,  1429,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    1,   167 ),
};

/* dm 39: dm_vec2 */
const Sint32 pl08_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,  1430,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    1,   168 ),
};

/* dm 41: dm_vec3 */
const Sint32 pl08_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,  1431,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    1,   169 ),
};

/* dm 42: dm_vec4 */
const Sint32 pl08_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1432,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    1,   170 ),
	CG_NEXT( pl08_dm_42 ),
};

const Sint32 pl08_dm_46[] = {
	CG_FRAME(    12,          0,    0,   13,  1424,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    1,    99 ),
	CG_FRAME(    12, FRAME_LOOP,    0,   13,  1423,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    1,    98 ),
	CG_NEXT( pl08_dm_27 ),
};

const Sint32 pl08_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,  1429,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   167 ),
	CG_FRAME(     2,          0,    0,    0,   945,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     2,          0,    0,    0,   946,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    59 ),
	CG_FRAME(     2,          0,    0,    0,   947,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    60 ),
	CG_FRAME(     2,          0,    0,    0,   948,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    61 ),
	CG_FRAME(     3,          0,    0,    0,   949,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    62 ),
};

const Sint32 pl08_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   937,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   938,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl08_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,  1437,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    48 ),
	CG_FRAME(    14,          0,    0,    0,  1438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    49 ),
	CG_FRAME(    16,          0,    0,    0,  1439,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    50 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,  1438,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    49 ),
	CG_NEXT( pl08_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl08_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   957,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    76 ),
	CG_FRAME(     4,          0,    0,    0,   958,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    77 ),
	CG_FRAME(     4,          0,    0,    0,   959,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    78 ),
	CG_FRAME(     4,          0,    0,    0,   960,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    79 ),
	CG_FRAME(     4,          0,    0,    0,   961,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    80 ),
	CG_FRAME(     4,          0,    0,    0,   962,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    81 ),
	CG_FRAME(     4,          0,    0,    0,   963,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   963,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl08_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,  1410,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	CG_FRAME(    16,          0,    0,    0,  1461,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   175 ),
	CG_FRAME(    10,          0,    0,    0,  1462, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   176 ),
	CG_FRAME(     9,          0,    0,    0,  1463,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   177 ),
	0x00000008,
	0xffff05b8,
};

const Sint32 pl08_grp07_00[] = {
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -78,  16,     0,   0,        0,   185,      5,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -77,   8,     0,   0,        0,   186,      5,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -76,   6,     0,   0,        0,   187,      5,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -75,   6,     0,   0,        0,   188,      5,  255,   255 ),
};

const Sint32 pl08_grp07_02[] = {
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -74,   6,     0,   0,        0,   189,      5,   51,    20 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -73,   6,     0,   0,        0,   190,      5,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -72,   6,     0,   0,        0,   191,      5,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   1,   -71,  16,     0,   0,        0,   156,      5,  255,   255 ),
	CG_FRAME(     8,          0,    3,    0,  -256, 0x0000,   0,    0,   1,   -82,   4,     0,   0,        0,   189,      3,  255,   255 ),
};

const Sint32 pl08_grp07_03[] = {
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    76,   4,     0,   0,        0,   190,      3,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    77,   4,     0,   0,        0,   191,      3,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    78,   4,     0,   0,        0,   192,      3,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    79,   4,     0,   0,        0,   193,      3,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    80,   4,     0,   0,        0,   194,      3,  255,   255 ),
	CG_FRAME(     6,          0,    3,    0,     0, 0x0000,   0,    0,   0,    81,   4,     0,   0,        0,   195,      3,  255,   255 ),
	0x00030006,
	0x00000000,
	0x15000000,
};

const Sint32 pl08_grp07_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   963,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_grp07_03_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl08_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,  1410,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    27 ),
	0x00000010,
};

const Sint32 pl08_grp07_04[] = {
	CG_FRAME(   -75,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      175,    10,      0,    0,     0 ),
	CG_FRAME(   -74,          5,   64,   20,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      176,     9,      0,    0,     0 ),
	CG_FRAME(   -73,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      177,     8,      0,    0,     0 ),
	CG_FRAME(   -72,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      178,    16,      0,    0,     0 ),
	CG_FRAME(   -71,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      179,     8,      0,    0,     0 ),
	CG_FRAME(   -70,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      180,     6,      0,    0,     0 ),
	CG_FRAME(   -69,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      181,     6,      0,    0,     0 ),
};

const Sint32 pl08_grp07_05[] = {
	CG_FRAME(   -68,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      182,     6,      0,    0,     0 ),
	CG_FRAME(   -67,          5,   51,   20,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      183,     6,      0,    0,     0 ),
	CG_FRAME(   -66,          5,   -1,   -1,     6, 0x0003,   0,    0,   0,     0,   0,     0,   1,      184,     6,      0,    0,     0 ),
	0xffff05bf,
	0x00030006,
	0x00000000,
	0xb9010000,
};

const Sint32 pl08_grp07_05_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,  1436,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   174 ),
	CG_NEXT( pl08_grp07_05_loop ),
};

const Sint32 pl08_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,  1179, 0x1126,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     4,          0,    0,    0,  1180,     -1,  16,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,    87 ),
	CG_FRAME(     4,          0,    0,    0,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_unused_00[] = {	/* nothing reaches it */
	0x00000002,
	0xffff038b,
	0x00000001,
	0x00000000,
	0x01000000,
};

const Sint32 pl08_grp07_06[] = {
	CG_FRAME(     3,          0,    0,    0,  1179, 0x1227,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     4,          0,    0,    0,  1180,     -1,  16,  103,   0,     0,   0,     0,   0,        0,     0,      0,    0,    87 ),
	CG_FRAME(     8,          0,    0,    0,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,  1252,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    88 ),
	CG_FRAME(     4,          0,    0,    0,  1253, 0x1227,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     1,          0,    0,    0,  1254,     -1,  18,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     4,          0,    0,    0,  1254,     -1,  18,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     1,          0,    0,    0,  1254,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     6,          0,    0,    0,  1255,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
	CG_FRAME(     6,          0,    0,    0,  1256,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
};

const Sint32 pl08_grp07_08[] = {
	CG_FRAME(     4,          0,    0,    0,  1253,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1253,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
};

const Sint32 pl08_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,  1387,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   227 ),
	CG_FRAME(     3,          0,    0,    0,  1388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   228 ),
	CG_FRAME(     2,          0,    0,    0,  1406, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,    38 ),
	CG_FRAME(     3,          0,    0,    0,  1407,     -1,  40,   44,   0,     0,   0,     0,   0,        0,     0,      0,    1,    39 ),
	CG_FRAME(     4,          0,    0,    0,  1391,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
	CG_FRAME(     4,          0,    0,    0,  1392,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1392,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
};

const Sint32 pl08_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,  1181,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     5,          0,    0,    0,  1182, 0x1328,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(     3,          0,    0,    0,  1183,     -1,  19,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     1,          0,    0,    0,  1184,     -1,  20,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,    94 ),
	CG_FRAME(     2,          0,    0,    0,  1184,     -1,  20,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,    94 ),
	CG_FRAME(     5,          0,    0,    0,  1185,     -1,  20,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
#ifdef CVS2_REV2
	CG_FRAME(     6,          0,    0,    0,  1186,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
#else
	CG_FRAME(     6,          0,    0,    0,  1186,     -1,  20,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
#endif
	CG_FRAME(     7,          0,    0,    0,  1183,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     6,          0,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,  1187, 0x1123,  21,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    96 ),
	CG_FRAME(     2,          0,    0,    0,  1188,     -1,  21,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,    97 ),
	CG_FRAME(     2,          0,    0,    0,  1189,     -1,  21,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,    97 ),
	CG_FRAME(     5,          0,    0,    0,  1187,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    96 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1187,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    96 ),
};

const Sint32 pl08_unused_02[] = {	/* nothing reaches it */
	0x00000002,
	0xffff04e9,
	0x00000016,
	0x00000000,
	0x62000000,
	0x00000002,
	0x112304ea,
	0x00000016,
	0x00000000,
	0x63000000,
	0x00000004,
	0xffff04eb,
	0x00006816,
	0x00000000,
	0x64000000,
};

const Sint32 pl08_grp07_30[] = {
	CG_FRAME(     3,          0,    0,    0,  1263,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   100 ),
	CG_FRAME(     2,          0,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
};

const Sint32 pl08_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,  1257,     -1,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    98 ),
	CG_FRAME(     2,          0,    0,    0,  1258,     -1,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
	CG_FRAME(     2,          0,    0,    0,  1259, 0x1224,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   100 ),
	CG_FRAME(     3,          0,    0,    0,  1260,     -1,  23,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     3,          0,    0,    0,  1261,     -1,  23,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     3,          0,    0,    0,  1262,     -1,  23,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     7,          0,    0,    0,  1263,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   100 ),
	CG_FRAME(     6,          0,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
};

const Sint32 pl08_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,  1190, 0x1325,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    2,    21 ),
	CG_FRAME(     4,          0,    0,    0,  1191,     -1,  66,  141,   4,     0,   0,     0,   0,        0,     0,      0,    2,    22 ),
};

const Sint32 pl08_grp07_12[] = {
	CG_FRAME(     2,          0,    0,    0,  1192,     -1,  67,  144,   4,     0,   0,     0,   0,        0,     0,      0,    2,    23 ),
	CG_FRAME(     4,          0,    0,    0,  1193,     -1,  67,  144,   0,     0,   0,     0,   0,        0,     0,      0,    2,    24 ),
	CG_FRAME(     3,          0,    0,    0,  1194,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    25 ),
	CG_FRAME(     7,          0,    0,    0,  1195,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    26 ),
};

const Sint32 pl08_grp07_13[] = {
	CG_FRAME(     6,          0,    0,    0,  1196,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    27 ),
	CG_FRAME(     5,          0,    0,    0,  1197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    28 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1197,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    2,    28 ),
};

const Sint32 pl08_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,  1290,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    1,  1291,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   102 ),
	CG_FRAME(     6,          0,    0,    0,  1292,     -1,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   103 ),
	CG_FRAME(    10,          0,    0,    1,  1293, 0x1224,  50,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   104 ),
	CG_FRAME(     2,          0,    0,    0,  1294,     -1,  24,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,   105 ),
	CG_FRAME(     4,          0,    0,    0,  1295,     -1,  25,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,   106 ),
};

const Sint32 pl08_grp07_14[] = {
	CG_FRAME(    11,          0,    0,    0,  1296,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   107 ),
	CG_FRAME(     7,          0,    0,    0,  1290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_atck_30[] = {
	CG_FRAME(     2,          0,    0,    0,  1238,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,          0,    0,    0,  1239,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   212 ),
	CG_FRAME(     2,          0,    0,    0,  1240,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   201 ),
	CG_FRAME(     2,          0,    0,    0,  1241,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   202 ),
	CG_FRAME(     4,          0,    0,    0,  1242,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   203 ),
	CG_FRAME(     3,          0,    0,    0,  1243, 0x1325,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   204 ),
	CG_FRAME(     2,          0,    0,    0,  1244,     -1,   1,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,   205 ),
	CG_FRAME(     2,          0,    0,    1,  1245,     -1,  39,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,   206 ),
	CG_FRAME(     2,          0,    0,    0,  1246,     -1,  39,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,   207 ),
	CG_FRAME(     2,          0,    0,    0,  1247,     -1,  39,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,   207 ),
	CG_FRAME(     6,          0,    0,    0,  1248,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   208 ),
	CG_FRAME(     7,          0,    0,    1,  1249,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   209 ),
	CG_FRAME(     6,          0,    0,    0,  1250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_grp07_15[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,  1250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,  1198, 0x1126,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
	CG_FRAME(     4,          0,    0,    0,  1199,     -1,  26,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,   184 ),
	CG_FRAME(     4,          0,    0,    0,  1198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
};

const Sint32 pl08_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,  1264, 0x1227,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
};

const Sint32 pl08_grp07_16[] = {
	CG_FRAME(     2,          0,    0,    0,  1265,     -1,  27,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     1,          0,    0,    0,  1266,     -1,  28,   65,   0,     0,   0,     0,   0,        0,     0,      0,    0,   187 ),
	CG_FRAME(     2,          0,    0,    0,  1266,     -1,  28,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,   187 ),
	CG_FRAME(     3,          0,    0,    0,  1267,     -1,  28,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,  1268,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
#else
	CG_FRAME(     2,          0,    0,    0,  1268,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
#endif
	CG_FRAME(     9,          0,    0,    0,  1269,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
};

const Sint32 pl08_grp07_17[] = {
	CG_FRAME(     8,          0,    0,    0,  1264,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1264,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
};

const Sint32 pl08_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,  1200, 0x1328,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     3,          0,    0,    0,  1201,     -1,  27,  109,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     1,          0,    0,    0,  1202,     -1,  29,  109,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1202,     -1,  29,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     3,          0,    0,    0,  1203,     -1,  29,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     3,          0,    0,    0,  1204,     -1,  29,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
#ifdef CVS2_REV2
	CG_FRAME(     2,          0,    0,    0,  1205,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
#else
	CG_FRAME(     2,          0,    0,    0,  1205,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
#endif
	CG_FRAME(    10,          0,    0,    0,  1206,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     9,          0,    0,    0,  1200,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     4,          0,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

const Sint32 pl08_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,  1207, 0x1123,   2,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,   169 ),
	CG_FRAME(     2,          0,    0,    0,  1208,     -1,  30,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,   170 ),
	CG_FRAME(     2,          0,    0,    0,  1209,     -1,  30,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,   170 ),
	0x00000004,
};

const Sint32 pl08_grp07_18[] = {
	CG_FRAME(   -73,          4,   -1,   -1,     2, 0x0003,   0,    0,   0,     0,   0,     0,   0,      169,     1,     64,    0,     0 ),
	CG_FRAME(   -73,          4,   -1,   -1,     2, 0x0003,   0,    0,   0,     0,   0,     0,   0,      169,     2,      0,    0,     0 ),
	CG_FRAME(   -10,          4,   -1,   -1,     2, 0x0000,   0,    0,   0,     0,   0,     0,   0,      171,     3,      0,    0,     0 ),
	0x112304f7,
};

const Sint32 pl08_grp07_19[] = {
	CG_FRAME(    31,          0,    4,    0,     0, 0x0000,   0,    0,   0,   -84,   3,     0,   0,        0,   248,      4,  255,   255 ),
	CG_FRAME(    32, 0x28 | FRAME_END,    0,    0,     0, 0x0000,   0,    0,   0,   -83,   4,     0,   0,        0,   193,      4,  255,   255 ),
};

const Sint32 pl08_unused_03[] = {	/* nothing reaches it */
	0x00030020,
	0x00000000,
	0xd9000000,
	0x00000003,
	0xffff04f9,
	0x0003001f,
};

const Sint32 pl08_grp07_26[] = {
	CG_FRAME(     0,          0,    0,    0,     0, 0xae00,   1,   64,   0,     0, 249,     4,  -1,      255,    31,      0,    3,     0 ),
	0x00000000,
	0xae000000,
};

const Sint32 pl08_atck_16[] = {
	CG_FRAME(     2,          4,    0,    0,  1270,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   171 ),
	0x00000003,
	0x122404f7,
	0x0000001f,
	0x00000000,
};

const Sint32 pl08_grp07_20[] = {
	CG_FRAME(     0,          0,    0,  -84,     6, 0x0000, 248,    4, 255,    -1,  32,    14,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,  -83,     6, 0x0000, 193,    4, 255,    -1,  32,     0,   3,        0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,  -39,     5, 0x0000, 249,    4, 255,    -1,  31,     0,   3,        0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,  -82, 16385, 0x0000, 249,    4, 255,    -1,  31,     0,   3,        0,     0,      0,    0,     0 ),
	0xae000000,
};

const Sint32 pl08_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,  1210,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   171 ),
	CG_FRAME(     4,          0,    0,    0,  1211, 0x1430,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   172 ),
	0x01000004,
};

const Sint32 pl08_grp07_27[] = {
	CG_FRAME(   -68,          4,   -1,   -1,  3872, 0x0000,   0,    0,   0,     0,   0,     0,   0,      234,     4,      0,    0,     1 ),
	CG_FRAME(   -67,          4,   -1,   -1,  3872, 0x0000,   0,    0,   0,     0,   0,     0,   0,      234,     1,      0,    0,     1 ),
	CG_FRAME(   -66,          4,   -1,   -1,  3872, 0x0000,   0,    0,   0,     0,   0,     0,   0,      235,     3,      0,    0,     1 ),
	CG_FRAME(   -66,          4,   -1,   -1,    32, 0x0003,   0,    0,   0,     0,   0,     0,   0,      235,     6,      0,    0,     0 ),
	CG_FRAME(   -65,          4,   -1,   -1,    32, 0x0003,   0,    0,   0,     0,   0,     0,   0,      216,     6,      0,    0,     0 ),
	CG_FRAME(   -64,          4,   -1,   -1,    32, 0x0003,   0,    0,   0,     0,   0,     0,   0,      216,     6,      0,    0,     0 ),
	CG_FRAME(   -63,          4,   -1,   -1,    32, 0x0003,   0,    0,   0,     0,   0,     0,   0,      217,     6,      0,    0,     0 ),
	0xffff04c2,
};

const Sint32 pl08_grp07_21[] = {
	CG_FRAME(    31,          0,    3,    0,     0, 0x0000,   0,    0,   0,   -82,   6,    64,   0,        0,   194,      4,  255,   255 ),
	0x0003001f,
	0x00000000,
	0xae000000,
};

const Sint32 pl08_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,  1219, 0x1120,  57,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,   192 ),
	0x00000016,
	0xffff04c4,
	0x1e001021,
};

const Sint32 pl08_grp07_22[] = {
	CG_FRAME(     0,          0,    0,    0,     0, 0xc100,   3,    0,   0,     0, 195,     4,  -1,      255,    57,      0,    3,    27 ),
	0x00000000,
	0xc0000000,
};

const Sint32 pl08_grp07_22_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   937,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	0x00008004,
	0xffff03aa,
	0x00030039,
	0x00000000,
};

const Sint32 pl08_grp07_28[] = {
	CG_FRAME(     0,          0,    0,   26, 14552, 0x0000,   4,    0,   0,     0, 205,     4,  38,       17,    57,      0,    0,    21 ),
	CG_FRAME(     0,          0,    0,    0,     0, 0xaf00,  22,    0,   0,     0, 206,     4,  -1,      255,    34,    105,    0,    18 ),
	CG_FRAME(     0,          0,    0,    0,     0, 0xb000,   8,  128,   0,     0, 205,     4,  -1,      255,    57,      0,    3,    21 ),
	0x00000000,
	0xaf000000,
	0x000038d8,
};

const Sint32 pl08_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,  1229, 0x1227,  57,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,   175 ),
	CG_FRAME(    10,          0,    0,    0,  1230,     -1,  34,   17,   0,    18,   0,     0,   0,        0,     0,      0,    0,   176 ),
	0x00008008,
	0xffff04cd,
	0x15030039,
};

const Sint32 pl08_grp07_23[] = {
	0x00000000,
	0xaf000000,
	0x000038d8,
};

const Sint32 pl08_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,  1221, 0x1328,  57,    0,   0,    27,   0,     0,   0,        0,     0,      0,    0,   177 ),
	CG_FRAME(     8,          0,    0,    0,  1222,     -1,  35,   18,   0,    39,   0,     0,   0,        0,     0,      0,    0,   178 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,  1221,     -1,  57,    0,   3,    27,   0,     0,   0,        0,     0,      0,    0,   177 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    0,  1229, 0x1328,  57,    0,   0,    21,   0,     0,   0,        0,     0,      0,    0,   175 ),
	CG_FRAME(     8,          0,    0,    0,  1230,     -1,  34,  106,   0,    18,   0,     0,   0,        0,     0,      0,    0,   176 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1229,     -1,  57,    0,   3,    21,   0,     0,   0,        0,     0,      0,    0,   175 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,  1223, 0x1123,  57,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_FRAME(    22,          0,    0,    0,  1224,     -1,  37,  140,   0,    43,   0,     0,   0,        0,     0,      0,    0,   180 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1223,     -1,  57,    0,   3,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_atck_27[] = {
	CG_FRAME(     4,          0,    0,    0,  1231, 0x1123,  57,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,   181 ),
	CG_FRAME(     4,          0,    0,    0,  1232,     -1,  36,   19,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4,          0,    0,    0,  1233,     -1,  36,   19,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4,          0,    0,    0,  1232,     -1,  36,   19,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4,          0,    0,    0,  1233,     -1,  36,   19,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4,          0,    0,    0,  1232,     -1,  36,   19,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1231,     -1,  36,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,   181 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,  1223, 0x1123,  57,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_FRAME(    22,          0,    0,    0,  1224,     -1,  37,  107,   0,    43,   0,     0,   0,        0,     0,      0,    0,   180 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1223,     -1,  57,    0,   3,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,  1223, 0x1224,  57,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_FRAME(    11,          0,    0,    0,  1224,     -1,  37,   20,   0,    43,   0,     0,   0,        0,     0,      0,    0,   180 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,  1223,     -1,  57,    0,   3,    40,   0,     0,   0,        0,     0,      0,    0,   179 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    0,  1231,     -1,  57,    0,   0,    32,   0,     0,   0,        0,     0,      0,    0,   181 ),
	CG_FRAME(     2,          0,    0,    0,  1232,     -1,  36,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     2,          0,    0,    0,  1233,     -1,  36,  108,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     2,          0,    0,    0,  1232,     -1,  36,    0,   0,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     5,          0,    0,    0,  1233,     -1,  36,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,   182 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1231,     -1,  57,    0,   3,    32,   0,     0,   0,        0,     0,      0,    0,   181 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,  1225,     -1,  57,    0,   0,    40,   0,     0,   0,        0,     0,      0,    0,   156 ),
	CG_FRAME(     3,          0,    0,    0,  1226, 0x1325,  57,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,   157 ),
	CG_FRAME(     2,          0,    0,    0,  1227,     -1,  38,   21,   0,    29,   0,     0,   0,        0,     0,      0,    0,   158 ),
	CG_FRAME(     2,          0,    0,    0,  1228,     -1,  38,   21,   0,    29,   0,     0,   0,        0,     0,      0,    0,   159 ),
	CG_FRAME(     2,          0,    0,    0,  1227,     -1,  38,   21,   0,    29,   0,     0,   0,        0,     0,      0,    0,   158 ),
	CG_FRAME(     2,          0,    0,    0,  1228,     -1,  38,   21,   0,    29,   0,     0,   0,        0,     0,      0,    0,   159 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,  1226,     -1,  57,    0,   3,    39,   0,     0,   0,        0,     0,      0,    0,   157 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_atck_32[] = {
	CG_FRAME(     3,          0,    0,    0,  1179, 0x1126,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     4,          0,    0,   -1,  1180,     -1,  16,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,    87 ),
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,   -1,  1179,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
#else
	CG_FRAME(     4,          0,    0,   -1,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
#endif
	CG_FRAME(     1,  FRAME_END,    0,    0,  1179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_atck_34[] = {
	CG_FRAME(     4,          0,    0,    0,  1198, 0x1126,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
	CG_FRAME(     4,          0,    0,   -1,  1199,     -1,  26,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,   184 ),
#ifdef CVS2_REV2
	CG_FRAME(     4,          0,    0,   -1,  1198,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
#else
	CG_FRAME(     4,          0,    0,   -1,  1198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
#endif
	CG_FRAME(     1,  FRAME_END,    0,    0,  1198,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   183 ),
};

/* nml 71: sake_atck_set */
const Sint32 pl08_nml_71[] = {
	CG_FRAME(     3,          0,    0,    0,  1252,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    88 ),
	CG_FRAME(     4,          0,    0,    0,  1253, 0x1227,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     6,          0,    0,    0,  1254,     -1,  18,  145,   0,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     3,          0,    0,    0,  1255,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
	CG_FRAME(     2,          0,    0,    0,  1256,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
	CG_FRAME(     4,          0,    0,    0,  1253,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1253,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
};

/* nml 72: sake_atck_set */
const Sint32 pl08_nml_72[] = {
	CG_FRAME(     2,          0,    0,    0,  1257,     -1,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    98 ),
	CG_FRAME(     2,          0,    0,    0,  1258,     -1,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
	CG_FRAME(     2,          0,    0,    0,  1259, 0x1224,  22,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   100 ),
	CG_FRAME(     3,          0,    0,    0,  1260,     -1,  23,  146,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     3,          0,    0,    0,  1261,     -1,  23,  146,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     3,          0,    0,    0,  1262,     -1,  23,  146,   0,     0,   0,     0,   0,        0,     0,      0,    0,   101 ),
	CG_FRAME(     7,          0,    0,    0,  1263,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   100 ),
	CG_FRAME(     6,          0,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    99 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl08_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     4,          0,    0,    0,  1011,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
};

const Sint32 pl08_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,  1012,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   188 ),
	CG_FRAME(     4,          0,    0,    0,  1013,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   189 ),
	CG_FRAME(     4,          0,    0,    0,  1014,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   190 ),
	CG_FRAME(     4,          0,    0,    0,  1015,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   191 ),
	CG_FRAME(     4,          0,    0,    0,  1016,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   192 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1017,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   193 ),
	CG_NEXT( pl08_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl08_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1010,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_NEXT( pl08_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl08_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   994,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    48 ),
	CG_FRAME(     1,          0,    0,    0,   995,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    49 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   995,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    49 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl08_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   994,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    48 ),
	CG_FRAME(     2,          0,    0,    0,   995,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    49 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   995,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    49 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl08_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   996,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    50 ),
	CG_FRAME(     2,          0,    0,    0,   997,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    51 ),
	CG_FRAME(     2,          0,    0,    0,   998,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    52 ),
	CG_FRAME(     2,          0,    0,    0,   999,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    53 ),
	CG_FRAME(     2,          0,    0,    0,  1000,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    53 ),
	CG_FRAME(     2,          0,    0,    0,  1001,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    53 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1001,     -1,  53,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    53 ),
};

const Sint32 pl08_unk_04_02[] = {
	CG_FRAME(     3,          0,    0,    0,  1003,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    54 ),
	CG_FRAME(     3,          0,    0,    0,  1004,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    55 ),
	CG_FRAME(     3,          0,    0,    0,  1005,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    56 ),
	CG_FRAME(     3,          0,    0,    0,  1006,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    57 ),
	CG_FRAME(     3,          0,    0,    0,  1007,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    58 ),
	CG_FRAME(     3,          0,    0,    0,  1008,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    58 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1009,     -1,  54,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    58 ),
};

/* own 48: pl08_nage_int */
const Sint32 pl08_own_48[] = {
	CG_FRAME(    15,          0,    0,    0,  1365,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   123 ),
	CG_FRAME(     4,          0,    0,    0,  1366, 0x3008,   0,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,   124 ),
	CG_FRAME(     4,          0,    0,    0,  1367,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,   125 ),
	CG_FRAME(     6,          0,    0,    4,  1368,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,   126 ),
	CG_FRAME(     5,          0,    0,    0,  1369,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,   127 ),
	CG_FRAME(     6,          0,    0,    1,  1370,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,   127 ),
	CG_FRAME(    15,          0,    0,    0,  1371,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,   127 ),
	CG_FRAME(     2,          0,    0,    2,   951,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   210 ),
	CG_FRAME(     2,          0,    0,    0,   952,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   211 ),
	CG_FRAME(     2,          0,    0,    0,   953,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   212 ),
	CG_FRAME(     2,          0,    0,    0,   953,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   212 ),
};

const Sint32 pl08_own_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   907,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_NEXT( pl08_own_48_loop ),
};

/* own 49: pl08_nage_int */
const Sint32 pl08_own_49[] = {
	CG_FRAME(    15,          0,    2,    0,  1278,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    22,      0,    1,   195 ),
	CG_FRAME(     4,          0,    2,    0,  1279, 0x3007,   0,    0,   3,     0,   0,     0,   0,        0,    23,      0,    1,   196 ),
	CG_FRAME(     4,          0,    0,    4,  1280, 0x1025,   0,    0,   3,     0,   0,     0,   0,        0,    24,      0,    1,   197 ),
	CG_FRAME(     4,          0,    0,    0,  1281,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    25,      0,    1,   198 ),
	CG_FRAME(     4,          0,    0,    0,  1282,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    26,      0,    1,   199 ),
	CG_FRAME(     4,          0,    0,    0,  1283,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    27,      0,    1,   200 ),
	CG_FRAME(     4,          0,    0,    0,  1284,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    28,      0,    1,   201 ),
	CG_FRAME(     4,          0,    0,    1,  1285,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    29,      0,    1,   202 ),
	CG_FRAME(     4,          0,    0,    2,  1286,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   203 ),
	CG_FRAME(     4,          0,    0,    0,  1287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   204 ),
	CG_FRAME(     4,          0,    0,    0,  1288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   205 ),
	CG_FRAME(     4,          0,    0,    0,  1289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   206 ),
};

const Sint32 pl08_own_49_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1289,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   206 ),
	CG_NEXT( pl08_own_49_loop ),
};

/* own 51: pl08_nage_int */
const Sint32 pl08_own_51[] = {
	CG_FRAME(    15,          0,    0,    0,  1379,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,   138 ),
	CG_FRAME(     4,          0,    0,    0,  1380,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,   138 ),
	CG_FRAME(     5,          0,    0,    0,  1381,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,   139 ),
	CG_FRAME(     4,          0,    0,    0,  1382, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,   140 ),
	CG_FRAME(     6,          0,    0,    1,  1383,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,   141 ),
	CG_FRAME(     6,          0,    0,    0,  1384,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,   141 ),
	CG_FRAME(     6,          0,    0,    0,  1385,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,   141 ),
};

const Sint32 pl08_own_51_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1385,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,   141 ),
	CG_NEXT( pl08_own_51_loop ),
};

/* own 50: pl08_nage_int */
const Sint32 pl08_own_50[] = {
	CG_FRAME(    15,          0,    0,    0,  1372,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    10,      0,    1,   103 ),
	CG_FRAME(     4,          0,    0,    0,  1373,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    11,      0,    1,   104 ),
	CG_FRAME(     4,          0,    0,    0,  1374, 0x300c,   0,    0,   3,     0,   0,     0,   0,        0,    21,      0,    1,   105 ),
	CG_FRAME(    12,          0,    0,    1,  1375,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    21,      0,    1,   105 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,  1376,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   105 ),
	CG_NEXT( pl08_nml_51 ),
};

/* own 45: pl08_spb0 */
const Sint32 pl08_own_45[] = {
	CG_FRAME(     2,          0,    0,    1,  1297,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     8,          0,    0,    0,  1298, 0x301b,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     8,          0,    0,    0,  1299,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     3,          0,    0,    1,  1300,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     3,          0,    0,    0,  1301,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     8,          0,    0,    2,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     8,          0,    0,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     4,          0,    0,    5,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,          0,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_45_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_own_45_loop ),
};

/* own 46: pl08_spc0 */
const Sint32 pl08_own_46[] = {
	CG_FRAME(     2,          0,    0,    1,  1297,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     8,          0,    0,    0,  1298, 0x3008,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     8,          0,    0,    0,  1299,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     8,          0,    0,    0,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
};

/* own 47: pl08_spc2 */
const Sint32 pl08_own_47[] = {
	CG_FRAME(     4,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,          0,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_58[] = {
	CG_FRAME(     1,          0,    0,    0,  1305,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    1,  1306,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1398,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,    36 ),
	CG_FRAME(     3,          0,    0,    0,  1399,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,    37 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1305,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

const Sint32 pl08_own_58_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,  1305,     -1,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_NEXT( pl08_own_58_loop ),
};

/* own 8: barcelona_set (8 + atck_level) */
const Sint32 pl08_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    1,  1306, 0x301b,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307, 0x1028,  68,   36,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  68,   36,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  68,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

const Sint32 pl08_own_09[] = {
	CG_FRAME(     1,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     3,          0,    0,    1,  1306, 0x301b,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307, 0x1028,  68,   37,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  68,   37,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  68,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

const Sint32 pl08_own_10[] = {
	CG_FRAME(     1,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     4,          0,    0,    1,  1306, 0x301b,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307, 0x1028,  68,   38,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  68,   38,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  68,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

/* own 1: pl08_sp10 (1 + atck_level) */
const Sint32 pl08_own_01[] = {
	CG_FRAME(     6,          0,    0,    1,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,   25,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1200, 0x3009,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1201, 0x1028,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    0,  1202,     -1,  29,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1203,     -1,  29,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    0,  1204,     -1,  29,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     5,          0,    0,    0,  1205,     -1,  29,   26,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     6,          0,    0,    0,  1206,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     5,          0,    0,    0,  1200,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

const Sint32 pl08_own_02[] = {
	CG_FRAME(     6,          0,    0,    1,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     1,          0,    0,    1,  1018,     -1,  44,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,   28,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    1,  1200, 0x3009,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    1,  1201, 0x1028,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    1,  1202,     -1,  29,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    1,  1203,     -1,  29,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    1,  1204,     -1,  29,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     5,          0,    0,    1,  1205,     -1,  29,   30,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     6,          0,    0,    1,  1206,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     5,          0,    0,    1,  1200,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

const Sint32 pl08_own_03[] = {
	CG_FRAME(     6,          0,    0,    1,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,   31,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     1,          0,    0,    1,  1018,     -1,  44,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,   32,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     1,          0,    0,    1,  1018,     -1,  44,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,   33,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,   34,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    1,  1200, 0x3009,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    1,  1201, 0x1028,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    1,  1202,     -1,  29,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    1,  1203,     -1,  29,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    1,  1204,     -1,  29,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     5,          0,    0,    1,  1205,     -1,  29,   35,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     6,          0,    0,    1,  1206,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     5,          0,    0,    1,  1200,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

/* own 40: pl08_spa0 (40 + atck_level) */
const Sint32 pl08_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(    50,          0,    0,    1,  1011,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
	CG_FRAME(     4,          0,    0,    0,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,  111,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,  112,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1265,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     2,          0,    0,    0,  1266, 0x1028,  28,  113,   0,     0,   0,     0,   0,        0,     0,      0,    0,   187 ),
	CG_FRAME(     2,          0,    0,    0,  1267,     -1,  28,  114,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1268,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1269,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     1,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1201,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    0,  1202,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1203, 0x1028,  29,  115,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    0,  1204,     -1,  29,  116,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1205,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1206,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     1,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1181,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     2,          0,    0,    0,  1182,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(     2,          0,    0,    0,  1183, 0x1028,  19,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     1,          0,    0,    0,  1183,     -1,  19,  117,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     2,          0,    0,    0,  1184,     -1,  20,  117,   0,     0,   0,     0,   0,        0,     0,      0,    0,    94 ),
	CG_FRAME(    12,          0,    0,    0,  1185,     -1,  20,  118,   0,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     5,          0,    0,    0,  1186,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     7,          0,    0,    0,  1183,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     6,          0,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(    50,          0,    0,    1,  1011,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
	CG_FRAME(     4,          0,    0,    0,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,  119,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     2,          0,    0,    1,  1018,     -1,  44,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,  120,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,  121,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1265, 0x1028,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     2,          0,    0,    0,  1266,     -1,  28,  122,   0,     0,   0,     0,   0,        0,     0,      0,    0,   187 ),
	CG_FRAME(     2,          0,    0,    0,  1267,     -1,  28,  123,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1268,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1269,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     1,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1201,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    0,  1202, 0x1028,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1203,     -1,  29,  124,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    0,  1204,     -1,  29,  125,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1205,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1206,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     1,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1181,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     2,          0,    0,    0,  1182,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(     2,          0,    0,    0,  1183, 0x1028,  19,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     1,          0,    0,    0,  1183,     -1,  19,  126,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     2,          0,    0,    0,  1184,     -1,  20,  126,   0,     0,   0,     0,   0,        0,     0,      0,    0,    94 ),
	CG_FRAME(    12,          0,    0,    0,  1185,     -1,  20,  127,   0,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     5,          0,    0,    0,  1186,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     7,          0,    0,    0,  1183,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     6,          0,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

const Sint32 pl08_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,  1010,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   186 ),
	CG_FRAME(    50,          0,    0,    1,  1011,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   187 ),
	CG_FRAME(     4,          0,    0,    0,  1312,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   152 ),
	CG_FRAME(     5,          0,    0,    0,  1313, 0x3018,  51,  128,   0,     0,   0,     0,   0,        0,     0,      0,    0,   153 ),
	CG_FRAME(     4,          0,    0,    0,  1314,     -1,  51,  128,   0,     0,   0,     0,   0,        0,     0,      0,    0,   154 ),
	CG_FRAME(     3,          0,    0,    0,  1315,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   155 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     1,          0,    0,    1,  1018,     -1,  44,  129,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,  129,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     1,          0,    0,    1,  1018,     -1,  44,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1019,     -1,  44,  130,   0,     0,   0,     0,   0,        0,     0,      0,    0,    83 ),
	CG_FRAME(     4,          0,    0,    0,  1020,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    84 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,  44,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    85 ),
	CG_FRAME(     3,          0,    0,    0,  1018,     -1,  44,  131,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     3,          0,    0,    1,  1018,     -1,  44,  131,   0,     0,   0,     0,   0,        0,     0,      0,    0,    82 ),
	CG_FRAME(     2,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1265, 0x1028,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     2,          0,    0,    0,  1266,     -1,  28,  132,   0,     0,   0,     0,   0,        0,     0,      0,    0,   187 ),
	CG_FRAME(     2,          0,    0,    0,  1267,     -1,  28,  133,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1268,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   188 ),
	CG_FRAME(     1,          0,    0,    0,  1269,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   186 ),
	CG_FRAME(     1,          0,    0,    0,  1264,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   185 ),
	CG_FRAME(     2,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1201,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     2,          0,    0,    0,  1202, 0x1028,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   190 ),
	CG_FRAME(     2,          0,    0,    0,  1203,     -1,  29,  134,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     2,          0,    0,    0,  1204,     -1,  29,  135,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1205,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   191 ),
	CG_FRAME(     1,          0,    0,    0,  1206,     -1,  27,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   189 ),
	CG_FRAME(     1,          0,    0,    0,  1200,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,   102 ),
	CG_FRAME(     2,          0,    0,    0,  1181,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     2,          0,    0,    0,  1182,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(     2,          0,    0,    0,  1183, 0x1028,  19,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     1,          0,    0,    0,  1183,     -1,  19,  136,   0,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     2,          0,    0,    0,  1184,     -1,  20,  136,   0,     0,   0,     0,   0,        0,     0,      0,    0,    94 ),
	CG_FRAME(     8,          0,    0,    0,  1185,     -1,  20,  137,   0,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     2,          0,    0,    0,  1186,     -1,  20,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,    95 ),
	CG_FRAME(     2,          0,    0,    0,  1183,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    93 ),
	CG_FRAME(     2,          0,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,  1181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
};

/* own 43: pl08_spa5 */
const Sint32 pl08_own_43[] = {
	CG_FRAME(     1,          0,    0,    1,   907,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     1,          0,    0,    1,   929, 0x301c,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,   940,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     4,          0,    0,    0,   941,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    54 ),
	CG_FRAME(     4,          0,    0,    0,   942,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    55 ),
	CG_FRAME(     4,          0,    0,    0,   943,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    56 ),
	CG_FRAME(     4,          0,    0,    0,   944,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    57 ),
	CG_FRAME(     2,          0,    0,    0,   937,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     2,          0,    0,    0,   938,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     1,          0,    0,    0,  1305,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    0,  1306, 0x301b,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307, 0x1028,  42,  138,   0,     0,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,  1305,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

/* own 11: pl08_sp2_to_land, pl08_sp6_to_land; own 44: pl08_spa6 */
const Sint32 pl08_own_11[] = {
	CG_FRAME(     2,          0,    0,    1,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
	CG_FRAME(     3,          0,    0,    1,   911,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   218 ),
	CG_FRAME(     2,          0,    0,    2,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
	CG_FRAME(     6,          0,    0,    0,   930,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    22 ),
	CG_FRAME(     2,          0,    0,    0,   931,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    23 ),
	CG_FRAME(     2,          0,    0,    0,   932,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    24 ),
	CG_FRAME(     7,          0,    0,    0,   933,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    25 ),
	CG_FRAME(     7,          0,    0,    0,   934,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    25 ),
	CG_FRAME(     2,          0,    0,    0,   935,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    24 ),
	CG_FRAME(     2,          0,    0,    0,   936,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    23 ),
};

const Sint32 pl08_own_11_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   937,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   938,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_own_11_loop ),
};

/* own 61: pl08_sp24 */
const Sint32 pl08_own_61[] = {
	CG_FRAME(     4,          0,    0,    1,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
	CG_FRAME(     3,          0,    0,    1,   911,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   218 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
};

const Sint32 pl08_own_60[] = {
	CG_FRAME(     2,          0,    0,    0,   907,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    1,   929,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(    14,          0,    0,    0,   940,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     5,          0,    0,    0,   941,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    54 ),
	CG_FRAME(     4,          0,    0,    0,   942,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    55 ),
	CG_FRAME(     3,          0,    0,    0,   943,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    56 ),
	CG_FRAME(     4,          0,    0,    0,   944,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    57 ),
	CG_FRAME(     5,          0,    0,    0,   937,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
};

const Sint32 pl08_own_60_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   938,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   937,     -1,  57,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_own_60_loop ),
};

/* own 4: kabe_jmp0, pl08_sp60; own 6: kabe_jmp0 */
const Sint32 pl08_own_04[] = {
	CG_FRAME(     2,          0,    0,    1,   907,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
	CG_FRAME(     2,          0,    0,    2,   929, 0x301c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(    14,          0,    0,    0,   940,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     5,          0,    0,    1,   941,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    54 ),
	CG_FRAME(     4,          0,    0,    2,   942,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    55 ),
	CG_FRAME(     3,          0,    0,    3,   943,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    56 ),
	CG_FRAME(     4,          0,    0,    4,   944,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    57 ),
	CG_FRAME(     5,          0,    0,    5,   937,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
};

const Sint32 pl08_own_04_loop[] = {
	CG_FRAME(     4,          0,    0,    6,   938,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    6,   937,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_own_04_loop ),
};

/* own 5: pl08_sp20, pl08_sp64 */
const Sint32 pl08_own_05[] = {
	CG_FRAME(    13,          0,    0,    1,   940, 0x3018,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    53 ),
	CG_FRAME(     5,          0,    0,    0,   941,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    54 ),
	CG_FRAME(     4,          0,    0,    0,   942,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    55 ),
	CG_FRAME(     3,          0,    0,    0,   943,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    56 ),
	CG_FRAME(     4,          0,    0,    0,   944,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    57 ),
	CG_FRAME(     5,          0,    0,    0,   937,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
};

const Sint32 pl08_own_05_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   938,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   937,     -1,  62,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_own_05_loop ),
};

/* own 12: pl08_sp30 */
const Sint32 pl08_own_12[] = {
	CG_FRAME(     8,          0,    0,    0,  1316,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,   194 ),
	CG_FRAME(     8,          0,    0,    0,  1317, 0x301a,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,   195 ),
	CG_FRAME(     8,          0,    0,    0,  1318,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,   196 ),
	CG_FRAME(     1,          0,    0,    1,  1319,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,   197 ),
	CG_FRAME(     1,          0,    0,    1,  1320,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,    1,  1321,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,   -1,  1322,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     8,          0,    0,    0,  1323,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   199 ),
	CG_FRAME(     8,          0,    0,    0,  1324,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   200 ),
	CG_FRAME(     8,          0,    0,    0,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     8,          0,    0,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     8,          0,    0,    0,  1304,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1304,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_own_12_loop ),
};

/* own 13: pl08_sp40 */
const Sint32 pl08_own_13[] = {
	CG_FRAME(     1,          0,    0,    0,  1330, 0x300c,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   128 ),
	CG_FRAME(     1,          0,    0,    0,  1330, 0x1028,  45,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   128 ),
};

const Sint32 pl08_own_13_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1330,     -1,  45,   42,   2,     0,   0,     0,   0,        0,     0,      0,    0,   128 ),
	CG_NEXT( pl08_own_13_loop ),
};

/* own 14: pl08_sp41 (14 + atck_level) */
const Sint32 pl08_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,  1331,     -1,  43,   39,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1332,     -1,  43,   39,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_NEXT( pl08_own_14 ),
};

const Sint32 pl08_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,  1331,     -1,  43,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1332,     -1,  43,   40,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_NEXT( pl08_own_15 ),
};

const Sint32 pl08_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,  1331,     -1,  43,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1332,     -1,  43,   41,   2,     0,   0,     0,   0,        0,     0,      0,    0,   129 ),
	CG_NEXT( pl08_own_16 ),
};

/* own 19: pl08_sp42 */
const Sint32 pl08_own_19[] = {
	CG_FRAME(    15,          0,    0,    0,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
};

const Sint32 pl08_own_19_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   912,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   219 ),
	CG_NEXT( pl08_own_19_loop ),
};

/* own 17: pl08_sp41 */
const Sint32 pl08_own_17[] = {
	CG_FRAME(     5,          0,    0,    0,   945,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     4,          0,    0,    0,   946,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    59 ),
	CG_FRAME(     3,          0,    0,    0,   947,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    60 ),
	CG_FRAME(     4,          0,    0,    0,   948,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    61 ),
	CG_FRAME(     5,          0,    0,    0,   949,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    62 ),
};

/* own 18: pl08_sp41 */
const Sint32 pl08_own_18[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   938,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    26 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_own_59[] = {
	CG_FRAME(     5,          0,    0,    0,  1326,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    71 ),
	CG_FRAME(     5,          0,    0,    0,  1327,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    72 ),
	CG_FRAME(     5,          0,    0,    0,  1328,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    73 ),
	CG_FRAME(     5,          0,    0,    1,  1329,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    74 ),
	CG_FRAME(     5,          0,    0,    2,  1328,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    73 ),
	CG_FRAME(     5,          0,    0,    1,  1327,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    72 ),
	CG_FRAME(     5,          0,    0,    0,  1326,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    71 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,  1325,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    70 ),
	CG_NEXT( pl08_own_59 ),
};

/* own 38: pl08_sp90 */
const Sint32 pl08_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,  1182,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(    50,          0,    0,    1,  1182,     -1,  58,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    92 ),
	CG_FRAME(     4,          0,    0,    0,  1339, 0x3009,  17,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     4,          0,    0,    0,  1340, 0x1028,  18,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     2,          0,    0,    0,  1340,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    90 ),
	CG_FRAME(     5,          0,    0,    0,  1255,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
	CG_FRAME(     5,          0,    0,    0,  1256,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    91 ),
	CG_FRAME(     4,          0,    0,    0,  1253,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    89 ),
	CG_FRAME(     3,          0,    0,    0,  1251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    86 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   907,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     1 ),
};

/* own 39: pl08_sp93 */
const Sint32 pl08_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,  1341,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    30,      0,    0,   108 ),
	CG_FRAME(     4,          0,    0,    0,  1342,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,   109 ),
	CG_FRAME(     4,          0,    0,    0,  1343,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,   110 ),
	CG_FRAME(     4,          0,    0,    0,  1344,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,   111 ),
	CG_FRAME(     4,          0,    0,    1,  1345,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,   112 ),
	CG_FRAME(     4,          0,    0,    0,  1346,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   113 ),
	CG_FRAME(     4,          0,    0,    0,  1347,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   114 ),
	CG_FRAME(     4,          0,    0,    0,  1348,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   115 ),
	CG_FRAME(     4,          0,    0,    0,  1349,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1350,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   116 ),
	CG_FRAME(     4,          0,    0,    0,  1351,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   117 ),
	CG_FRAME(     4,          0,    0,    0,  1352,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   118 ),
	CG_FRAME(     4,          0,    0,    0,  1353,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   119 ),
	CG_FRAME(     4,          0,    0,    0,  1354, 0x300c,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   120 ),
	CG_FRAME(     4,          0,    0,    0,  1355, 0x1028,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   121 ),
	CG_FRAME(     4,          0,    0,    0,  1356,     -1,   0,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,   122 ),
	CG_FRAME(     4,          0,    0,    0,  1357,     -1,   0,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,   122 ),
	CG_FRAME(     4,          0,    0,    0,  1358,     -1,   0,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,   122 ),
	CG_FRAME(     4,          0,    0,    0,  1359,     -1,   0,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,   122 ),
	CG_FRAME(     4,          0,    0,    0,  1360,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   121 ),
	CG_FRAME(     4,          0,    0,    0,  1361,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   122 ),
	CG_FRAME(     4,          0,    0,    0,  1362,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   123 ),
	CG_FRAME(     4,          0,    0,    0,  1363,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   124 ),
	CG_FRAME(     4,          0,    0,    0,  1364,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,   125 ),
	CG_FRAME(     3,          0,    0,    1,  1300,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     3,          0,    0,    0,  1301,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     8,          0,    0,    0,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     8,          0,    0,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     4,          0,    0,    0,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_54[] = {
	CG_FRAME(     2,          0,    0,    0,   964,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     2,          0,    0,    0,   965,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     8,          0,    0,    0,   966,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_FRAME(     8,          0,    0,    1,   967,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
};

const Sint32 pl08_own_54_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   967,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,    75 ),
	CG_NEXT( pl08_own_54_loop ),
};

const Sint32 pl08_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,  1387,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   227 ),
	CG_FRAME(     3,          0,    0,    0,  1388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   228 ),
	CG_FRAME(     2,          0,    0,    0,  1389,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   229 ),
	CG_FRAME(     3,          0,    0,    0,  1390,     -1,  40,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,   230 ),
	CG_FRAME(     4,          0,    0,    0,  1391,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   231 ),
	CG_FRAME(     3,          0,    0,    0,  1392,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
};

const Sint32 pl08_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,  1387,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   227 ),
	CG_FRAME(     3,          0,    0,    0,  1388,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   228 ),
	CG_FRAME(     2,          0,    0,    0,  1406,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    1,    38 ),
	CG_FRAME(     3,          0,    0,    0,  1407,     -1,  40,   44,   0,     0,   0,     0,   0,        0,     0,      0,    1,    39 ),
	CG_FRAME(     4,          0,    0,    0,  1391,     -1,  40,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
	CG_FRAME(     4,          0,    0,    0,  1392,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    1,    20 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   908,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     2 ),
};

const Sint32 pl08_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,  1394,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   232 ),
	CG_FRAME(     2,          0,    0,    0,  1395,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,   233 ),
	CG_FRAME(     4,          0,    0,    1,  1212,     -1,  32,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,   234 ),
	CG_FRAME(     4,          0,    0,    1,  1213,     -1,  32,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,   234 ),
	CG_FRAME(     5,          0,    0,    1,  1214,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   235 ),
	CG_FRAME(     6,          0,    0,    0,  1215,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   216 ),
	CG_FRAME(     3,          0,    0,    0,  1216,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   216 ),
	CG_FRAME(     6,          0,    0,    0,  1217,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   217 ),
	CG_FRAME(     5,          0,    0,    0,  1218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   174 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   914,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   221 ),
};

/* own 26: pl08_sp62 */
const Sint32 pl08_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,  1333,     -1,  61,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   130 ),
	CG_FRAME(    46,          0,    0,    1,  1333,     -1,  61,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   130 ),
	CG_FRAME(     2,          0,    0,    0,  1334,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   131 ),
	CG_FRAME(     2,          0,    0,    0,  1335,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   132 ),
};

const Sint32 pl08_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1335,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   132 ),
	CG_NEXT( pl08_own_26_loop ),
};

/* own 27: pl08_sp70, pl08_sp75, pl08_sp76, pl08_sp7d */
const Sint32 pl08_own_27[] = {
	CG_FRAME(    10,          0,    0,    0,  1316,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,   194 ),
	CG_FRAME(     8,          0,    0,    0,  1317,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,   195 ),
	CG_FRAME(     6,          0,    0,    0,  1318,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,   196 ),
	CG_FRAME(     1,          0,    0,    1,  1319,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,   197 ),
	CG_FRAME(     1,          0,    0,    1,  1320,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,    1,  1321,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,   -1,  1322,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     4,          0,    1,    0,  1323,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,   199 ),
	CG_FRAME(     4,          0,    1,    0,  1324,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,   200 ),
	CG_FRAME(     4,          0,    1,    0,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,   145 ),
	CG_FRAME(     4,          0,    1,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,    63 ),
};

const Sint32 pl08_own_27_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    1,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,    63 ),
	CG_NEXT( pl08_own_27_loop ),
};

/* own 28: pl08_sp78 */
const Sint32 pl08_own_28[] = {
	CG_FRAME(    16,          0,    0,    0,  1316,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,   194 ),
	CG_FRAME(    14,          0,    0,    0,  1317, 0x301a,   0,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,   195 ),
	CG_FRAME(    12,          0,    0,    0,  1318,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,   196 ),
	CG_FRAME(     1,          0,    0,    1,  1319,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,   197 ),
	CG_FRAME(     1,          0,    0,    1,  1320,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,    1,  1321,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     1,          0,    0,   -1,  1322,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   198 ),
	CG_FRAME(     8,          0,    0,    0,  1323,     -1,   0,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,   199 ),
	CG_FRAME(     8,          0,    0,    0,  1324,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   200 ),
	CG_FRAME(     8,          0,    0,    0,  1302,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     8,          0,    0,    0,  1303,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     8,          0,    0,    0,  1304,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_28_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1304,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_NEXT( pl08_own_28_loop ),
};

/* own 29: s_barcelona_set (29 + atck_level) */
const Sint32 pl08_own_29[] = {
	CG_FRAME(     2,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    1,  1306, 0x1028,  62,   48,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307,     -1,  42,   49,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  42,   49,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  42,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

const Sint32 pl08_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    1,  1306, 0x1028,  42,   50,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     2,          0,    0,    1,  1306,     -1,  42,   51,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     2,          0,    0,    0,  1307,     -1,  42,   52,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  42,   52,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  42,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

const Sint32 pl08_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,  1305,     -1,  62,    0,   2,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
	CG_FRAME(     2,          0,    0,    1,  1306, 0x1028,  42,   53,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     2,          0,    0,    1,  1306,     -1,  42,   54,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     2,          0,    0,    1,  1306,     -1,  42,   55,   2,    16,   0,     0,   0,        0,     0,      0,    0,   147 ),
	CG_FRAME(     3,          0,    0,    0,  1307,     -1,  42,   56,   2,    16,   0,     0,   0,        0,     0,      0,    0,   148 ),
	CG_FRAME(     3,          0,    0,    0,  1308,     -1,  42,   56,   2,    16,   0,     0,   0,        0,     0,      0,    0,   149 ),
	CG_FRAME(     5,          0,    0,    0,  1309,     -1,  42,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   150 ),
	CG_FRAME(     4,          0,    0,    0,  1310,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   151 ),
	CG_FRAME(     3,          0,    0,    0,  1311,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,  1305,     -1,  62,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,   146 ),
};

/* own 20: pl08_sp50 (20 + atck_level) */
const Sint32 pl08_own_20[] = {
	CG_FRAME(     2,          0,    0,    1,  1297, 0x300c,  69,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,  1298, 0x143b,  70,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299, 0x1025,  47,   66,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  56,   67,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_own_21[] = {
	CG_FRAME(     2,          0,    0,    1,  1297, 0x300c,  69,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,          0,    0,    0,  1298, 0x143b,  70,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     7,          0,    0,    0,  1299, 0x1025,  47,   68,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  56,   69,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_own_22[] = {
	CG_FRAME(     2,          0,    0,    1,  1297, 0x300c,  69,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,          0,    0,    0,  1298, 0x143b,  70,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     5,          0,    0,    0,  1299, 0x1025,  47,   70,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  56,   71,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

/* own 23: pl08_sp52 (23 + atck_level) */
const Sint32 pl08_own_23[] = {
	CG_FRAME(     5,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_37[] = {
	CG_FRAME(     4,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

/* own 53: pl08_spe2 */
const Sint32 pl08_own_24[] = {
	CG_FRAME(     5,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     6,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_36[] = {
	CG_FRAME(     4,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     6,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

const Sint32 pl08_own_25[] = {
	CG_FRAME(     5,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     6,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

/* own 35: pl08_sp84 (35 + atck_level) */
const Sint32 pl08_own_35[] = {
	CG_FRAME(     4,          0,    0,    1,  1304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     8,  FRAME_END,    0,    1,  1297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
};

/* own 52: pl08_spe0 */
const Sint32 pl08_own_52[] = {
	CG_FRAME(     2,          0,    0,    1,  1297, 0x300c,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     2,          0,    0,    0,  1298, 0x143b,  46,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     7,          0,    0,    0,  1299, 0x1025,  47,  142,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  56,  143,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

/* own 32: pl08_sp80 (32 + atck_level) */
const Sint32 pl08_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   974, 0x301e,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(    50,          0,    0,    1,   974,     -1,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(     4,          0,    0,    0,  1297, 0x301b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,  1298, 0x143b,  57,   72,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299, 0x1025,  47,   73,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   74,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2,          0,    0,    0,  1303, 0x301c,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     3,          0,    0,    1,  1298, 0x143b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299, 0x1025,  47,   75,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   76,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   974, 0x301e,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(    50,          0,    0,    1,   974,     -1,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(     4,          0,    0,    0,  1297, 0x301b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,  1298, 0x143b,  57,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299, 0x1025,  47,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302, 0x301c,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2,          0,    0,    0,  1303, 0x143b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     3,          0,    0,    1,  1298, 0x1025,  57,   80,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299,     -1,  47,   81,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   82,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 pl08_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   974, 0x301e,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(    50,          0,    0,    1,   974,     -1,  58,    0,   2,     0,   0,     2,   0,        0,     0,      0,    0,    67 ),
	CG_FRAME(     4,          0,    0,    0,  1297, 0x301b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    21 ),
	CG_FRAME(     3,          0,    0,    0,  1298, 0x143b,  57,   83,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299,     -1,  47,   84,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   85,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302, 0x301b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2,          0,    0,    0,  1303, 0x143b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     3,          0,    0,    0,  1298, 0x1025,  57,   86,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299,     -1,  47,   87,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   88,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302, 0x301c,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2,          0,    0,    0,  1303, 0x143b,  57,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_FRAME(     3,          0,    0,    1,  1298, 0x1025,  57,   89,   2,     0,   0,     0,   0,        0,     0,      0,    0,    58 ),
	CG_FRAME(     6,          0,    0,    0,  1299,     -1,  47,   90,   2,     0,   0,     0,   0,        0,     0,      0,    0,   142 ),
	CG_FRAME(     5,          0,    0,    0,  1300,     -1,  57,   91,   2,     0,   0,     0,   0,        0,     0,      0,    0,   143 ),
	CG_FRAME(     4,          0,    0,    0,  1301,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   144 ),
	CG_FRAME(     3,          0,    0,    0,  1302,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,   145 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,  1303,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,    63 ),
	CG_NEXT( pl08_grp07_22_loop ),
};

const Sint32 *const pl08_ef_tbl[] = {
	pl08_ef_00, pl08_ef_01, pl08_ef_02, pl08_ef_03, pl08_ef_04, pl08_ef_05,
	pl08_ef_06, pl08_ef_07, pl08_ef_08, pl08_ef_09, pl08_ef_10, pl08_ef_11,
	0,
};

const Sint32 pl08_ef_00[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,    22,     -1 ),
	CG_NEXT( pl08_ef_00 ),
};

const Sint32 pl08_ef_01[] = {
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
};

const Sint32 pl08_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl08_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl08_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    1,     9,     -1 ),
};

const Sint32 pl08_ef_06[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    15,     -1 ),
};

const Sint32 pl08_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl08_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl08_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl08_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl08_ef_11[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,     5,     -1 ),
	CG_NEXT( pl08_ef_11 ),
};

const Sint32 *const pl08_shot_tbl[] = {
	pl08_shot_00, pl08_shot_01, pl08_shot_02, pl08_shot_03, pl08_shot_04, 0,
};

const Sint32 pl08_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   4,    0,   0,     0, 196,     1,  -1,      255,     4,    128,    0,     0 ),
	0xffff01c5,
	0x00006fcc,
};

const Sint32 pl08_shot_01[] = {
	CG_EF_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1 ),
	CG_NEXT( pl08_shot_01 ),
};

const Sint32 pl08_shot_02[] = {
	CG_FRAME(     5,          0,    0,    0,   900,     -1,   5,    0,   0,     0, 133,     3,  -1,      255,     5,      0,    0,     0 ),
	CG_FRAME(  -122,          3,   -1,   -1,     5, 0x0000, 135,    3, 255,    -1,   5,     0,   0,        0,   136,      3,  255,   255 ),
	CG_FRAME(     5,          0,    0,    0,   905,     -1,   5,  128,   0,     0, 138,     3,  -1,      255,   244,    111,    0,     0 ),
};

const Sint32 pl08_shot_03[] = {
	CG_FRAME(    72,          0,    0,    0,   892,     -1,   5,    0,   0,     0, 125,     3,  -1,      255,     5,      0,    0,     0 ),
	0xffff037e,
	0x00008005,
	0xffff037f,
	0x00007030,
};

const Sint32 pl08_shot_04[] = {
	CG_EF_FRAME(    72,          0,    0,    0,   896,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   897,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   898,     -1 ),
	CG_EF_FRAME(     5, FRAME_LOOP,    0,    0,   899,     -1 ),
	CG_NEXT( pl08_shot_04 ),
};

const Sint32 *const pl08_unk_10_00[] = {
	pl08_unk_10_00_00, pl08_unk_10_00_01, pl08_unk_10_00_02, pl08_unk_10_00_03, pl08_unk_10_00_04, pl08_unk_10_00_05,
	pl08_unk_10_00_06, pl08_unk_10_00_07, pl08_unk_10_00_08, pl08_unk_10_00_09, pl08_unk_10_00_10, pl08_unk_10_00_11,
	pl08_unk_10_00_12, pl08_unk_10_00_13, pl08_unk_10_00_14, pl08_unk_10_00_15, pl08_unk_10_00_16, pl08_unk_10_00_17,
	pl08_unk_10_00_18, pl08_unk_10_00_19, pl08_unk_10_00_20, pl08_unk_10_00_21, pl08_unk_10_00_22, pl08_unk_10_00_23,
	pl08_unk_10_00_24, pl08_unk_10_00_25, pl08_unk_10_00_26, pl08_unk_10_00_27, pl08_unk_10_00_28, pl08_unk_10_00_29,
	pl08_unk_10_00_30, pl08_unk_10_00_31, pl08_unk_10_00_32, pl08_unk_10_00_33, pl08_unk_10_00_34, pl08_unk_10_00_35,
	pl08_unk_10_00_36, pl08_unk_10_00_37, pl08_unk_10_00_38, pl08_unk_10_00_39, pl08_unk_10_00_40, pl08_unk_10_00_41,
	pl08_unk_10_00_42, pl08_unk_10_00_43, pl08_unk_10_00_44, pl08_unk_10_00_45, pl08_unk_10_00_46, pl08_unk_10_00_47,
	pl08_unk_10_00_48, pl08_unk_10_00_49, pl08_unk_10_00_50, pl08_unk_10_00_51, pl08_unk_10_00_52, pl08_unk_10_00_53,
	pl08_unk_10_00_54, pl08_unk_10_00_55, pl08_unk_10_00_56, pl08_unk_10_00_57, pl08_unk_10_00_58, pl08_unk_10_00_59,
	pl08_unk_10_00_60, pl08_unk_10_00_61, pl08_unk_10_00_62, pl08_unk_10_00_63, pl08_unk_10_00_64, pl08_unk_10_00_65,
	pl08_unk_10_00_66, pl08_unk_10_00_67, pl08_unk_10_00_68, pl08_unk_10_00_69, pl08_unk_10_00_70, pl08_unk_10_00_71,
	pl08_unk_10_00_72, pl08_unk_10_00_73, pl08_unk_10_00_74, pl08_unk_10_00_75, pl08_unk_10_00_76, pl08_unk_10_00_77,
	pl08_unk_10_00_78, pl08_unk_10_00_79, pl08_unk_10_00_80, pl08_unk_10_00_81, pl08_unk_10_00_82, pl08_unk_10_00_83,
	pl08_unk_10_00_84, pl08_unk_10_00_85, pl08_unk_10_00_86, pl08_unk_10_00_87, pl08_unk_10_00_88, pl08_unk_10_00_89,
	pl08_unk_10_00_90, pl08_unk_10_00_91, pl08_unk_10_00_92, pl08_unk_10_00_93, pl08_unk_10_00_94, pl08_unk_10_00_95,
	pl08_unk_10_00_96, pl08_unk_10_00_97, pl08_unk_10_00_98, pl08_unk_10_00_99, pl08_unk_10_00_100, pl08_unk_10_00_101,
	pl08_unk_10_00_102, pl08_unk_10_00_103, pl08_unk_10_00_104, pl08_unk_10_00_105, pl08_unk_10_00_106, pl08_unk_10_00_107,
	pl08_unk_10_00_108, pl08_unk_10_00_109, pl08_unk_10_00_110, pl08_unk_10_00_111, pl08_unk_10_00_112, pl08_unk_10_00_113,
	pl08_unk_10_00_114, pl08_unk_10_00_115, pl08_unk_10_00_116, pl08_unk_10_00_117, pl08_unk_10_00_118, pl08_unk_10_00_119,
	pl08_unk_10_00_120, pl08_unk_10_00_121, pl08_unk_10_00_122, pl08_unk_10_00_123, pl08_unk_10_00_124, pl08_unk_10_00_125,
	pl08_unk_10_00_126, pl08_unk_10_00_127, pl08_unk_10_00_128, pl08_unk_10_00_129, pl08_unk_10_00_130, pl08_unk_10_00_131,
	pl08_unk_10_00_132, pl08_unk_10_00_133, pl08_unk_10_00_134, pl08_unk_10_00_135, pl08_unk_10_00_136, pl08_unk_10_00_137,
	pl08_unk_10_00_138, pl08_unk_10_00_139, pl08_unk_10_00_140, pl08_unk_10_00_141, pl08_unk_10_00_142, pl08_unk_10_00_143,
	pl08_unk_10_00_144, pl08_unk_10_00_145, pl08_unk_10_00_146, pl08_unk_10_00_147, pl08_unk_10_00_148, pl08_unk_10_00_149,
	pl08_unk_10_00_150, pl08_unk_10_00_151, pl08_unk_10_00_152, pl08_unk_10_00_153, pl08_unk_10_00_154, pl08_unk_10_00_155,
	pl08_unk_10_00_156, pl08_unk_10_00_157, pl08_unk_10_00_158, pl08_unk_10_00_159, pl08_unk_10_00_160, pl08_unk_10_00_161,
	pl08_unk_10_00_162, pl08_unk_10_00_163, pl08_unk_10_00_164, pl08_unk_10_00_165, pl08_unk_10_00_166, pl08_unk_10_00_167,
	pl08_unk_10_00_168, pl08_unk_10_00_169, pl08_unk_10_00_170, pl08_unk_10_00_171, pl08_unk_10_00_172, pl08_unk_10_00_173,
	pl08_unk_10_00_174, pl08_unk_10_00_175, pl08_unk_10_00_176, pl08_unk_10_00_177, pl08_unk_10_00_178, pl08_unk_10_00_179,
	pl08_unk_10_00_180, pl08_unk_10_00_181, pl08_unk_10_00_182, pl08_unk_10_00_183, pl08_unk_10_00_184, pl08_unk_10_00_185,
	pl08_unk_10_00_186, pl08_unk_10_00_187, pl08_unk_10_00_188, pl08_unk_10_00_189, pl08_unk_10_00_190, pl08_unk_10_00_191,
	pl08_unk_10_00_192, pl08_unk_10_00_193, pl08_unk_10_00_194, pl08_unk_10_00_195, pl08_unk_10_00_196, pl08_unk_10_00_197,
	pl08_unk_10_00_198, pl08_unk_10_00_199, pl08_unk_10_00_200, pl08_unk_10_00_201, pl08_unk_10_00_202, pl08_unk_10_00_203,
	pl08_unk_10_00_204, pl08_unk_10_00_205, pl08_unk_10_00_206, pl08_unk_10_00_207, pl08_unk_10_00_208, pl08_unk_10_00_209,
	pl08_unk_10_00_210, pl08_unk_10_00_211, pl08_unk_10_00_212, pl08_unk_10_00_213, pl08_unk_10_00_214, pl08_unk_10_00_215,
	pl08_unk_10_00_216, pl08_unk_10_00_217, pl08_unk_10_00_218, pl08_unk_10_00_219, pl08_unk_10_00_220, pl08_unk_10_00_221,
	pl08_unk_10_00_222, pl08_unk_10_00_223, pl08_unk_10_00_224, pl08_unk_10_00_225, pl08_unk_10_00_226, pl08_unk_10_00_227,
	pl08_unk_10_00_228, pl08_unk_10_00_229, pl08_unk_10_00_230, pl08_unk_10_00_231, pl08_unk_10_00_232, pl08_unk_10_00_233,
	pl08_unk_10_00_234, pl08_unk_10_00_235, pl08_unk_10_00_236, pl08_unk_10_00_237, pl08_unk_10_00_238, pl08_unk_10_00_239,
	pl08_unk_10_00_240, pl08_unk_10_00_241, pl08_unk_10_00_242, pl08_unk_10_00_243, pl08_unk_10_00_244, pl08_unk_10_00_245,
	pl08_unk_10_00_246, pl08_unk_10_00_247, pl08_unk_10_00_248, pl08_unk_10_00_249, pl08_unk_10_00_250, pl08_unk_10_00_251,
	pl08_unk_10_00_252, pl08_unk_10_00_253, pl08_unk_10_00_254, pl08_unk_10_00_255, pl08_unk_10_00_256, pl08_unk_10_00_257,
	pl08_unk_10_00_258, pl08_unk_10_00_259, pl08_unk_10_00_260, pl08_unk_10_00_261, pl08_unk_10_00_262, pl08_unk_10_00_263,
	pl08_unk_10_00_264, pl08_unk_10_00_265, pl08_unk_10_00_266, pl08_unk_10_00_267, pl08_unk_10_00_268, pl08_unk_10_00_269,
	pl08_unk_10_00_270, pl08_unk_10_00_271, pl08_unk_10_00_272, pl08_unk_10_00_273, pl08_unk_10_00_274, pl08_unk_10_00_275,
	pl08_unk_10_00_276, pl08_unk_10_00_277, pl08_unk_10_00_278, pl08_unk_10_00_279, pl08_unk_10_00_280, pl08_unk_10_00_281,
	pl08_unk_10_00_282, pl08_unk_10_00_283, pl08_unk_10_00_284, pl08_unk_10_00_285, pl08_unk_10_00_286, pl08_unk_10_00_287,
	pl08_unk_10_00_288, pl08_unk_10_00_289, pl08_unk_10_00_290, pl08_unk_10_00_291, pl08_unk_10_00_292, pl08_unk_10_00_293,
	pl08_unk_10_00_294, pl08_unk_10_00_295, pl08_unk_10_00_296, pl08_unk_10_00_297, pl08_unk_10_00_298, pl08_unk_10_00_299,
	pl08_unk_10_00_300, pl08_unk_10_00_301, pl08_unk_10_00_302, pl08_unk_10_00_303, pl08_unk_10_00_304, pl08_unk_10_00_305,
	pl08_unk_10_00_306, pl08_unk_10_00_307, pl08_unk_10_00_308, pl08_unk_10_00_309, pl08_unk_10_00_310, pl08_unk_10_00_311,
	pl08_unk_10_00_312, pl08_unk_10_00_313, pl08_unk_10_00_314, pl08_unk_10_00_315, pl08_unk_10_00_316, pl08_unk_10_00_317,
	pl08_unk_10_00_318, pl08_unk_10_00_319, pl08_unk_10_00_320, pl08_unk_10_00_321, pl08_unk_10_00_322, pl08_unk_10_00_323,
	pl08_unk_10_00_324, pl08_unk_10_00_325, pl08_unk_10_00_326, pl08_unk_10_00_327, pl08_unk_10_00_328, pl08_unk_10_00_329,
	pl08_unk_10_00_330, pl08_unk_10_00_331, pl08_unk_10_00_332, pl08_unk_10_00_333, pl08_unk_10_00_334, pl08_unk_10_00_335,
	pl08_unk_10_00_336, pl08_unk_10_00_337, pl08_unk_10_00_338, pl08_unk_10_00_339, pl08_unk_10_00_340, pl08_unk_10_00_341,
	pl08_unk_10_00_342, pl08_unk_10_00_343, pl08_unk_10_00_344, pl08_unk_10_00_345, pl08_unk_10_00_346, pl08_unk_10_00_347,
	pl08_unk_10_00_348, pl08_unk_10_00_349, pl08_unk_10_00_350, pl08_unk_10_00_351, pl08_unk_10_00_352, pl08_unk_10_00_353,
	pl08_unk_10_00_354, pl08_unk_10_00_355, pl08_unk_10_00_356, pl08_unk_10_00_357, pl08_unk_10_00_358, pl08_unk_10_00_359,
	pl08_unk_10_00_360, pl08_unk_10_00_361, pl08_unk_10_00_362, pl08_unk_10_00_363, pl08_unk_10_00_364, pl08_unk_10_00_365,
	pl08_unk_10_00_366, pl08_unk_10_00_367, pl08_unk_10_00_368, pl08_unk_10_00_369, pl08_unk_10_00_370, pl08_unk_10_00_371,
	pl08_unk_10_00_372, pl08_unk_10_00_373, pl08_unk_10_00_374, pl08_unk_10_00_375, pl08_unk_10_00_376, pl08_unk_10_00_377,
	pl08_unk_10_00_378, pl08_unk_10_00_379, pl08_unk_10_00_380, pl08_unk_10_00_381, pl08_unk_10_00_382, pl08_unk_10_00_383,
	pl08_unk_10_00_384, pl08_unk_10_00_385, pl08_unk_10_00_386, pl08_unk_10_00_387, pl08_unk_10_00_388, pl08_unk_10_00_389,
	pl08_unk_10_00_390, pl08_unk_10_00_391, pl08_unk_10_00_392, pl08_unk_10_00_393, pl08_unk_10_00_394, pl08_unk_10_00_395,
	pl08_unk_10_00_396, pl08_unk_10_00_397, pl08_unk_10_00_398, pl08_unk_10_00_399, pl08_unk_10_00_400, pl08_unk_10_00_401,
	pl08_unk_10_00_402, pl08_unk_10_00_403, pl08_unk_10_00_404, pl08_unk_10_00_405, pl08_unk_10_00_406, pl08_unk_10_00_407,
	pl08_unk_10_00_408, pl08_unk_10_00_409, pl08_unk_10_00_410, pl08_unk_10_00_411, pl08_unk_10_00_412, pl08_unk_10_00_413,
	pl08_unk_10_00_414, pl08_unk_10_00_415, pl08_unk_10_00_416, pl08_unk_10_00_417, pl08_unk_10_00_418, pl08_unk_10_00_419,
	pl08_unk_10_00_420, pl08_unk_10_00_421, pl08_unk_10_00_422, pl08_unk_10_00_423, pl08_unk_10_00_424, pl08_unk_10_00_425,
	pl08_unk_10_00_426, pl08_unk_10_00_427, pl08_unk_10_00_428, pl08_unk_10_00_429, pl08_unk_10_00_430, pl08_unk_10_00_431,
	pl08_unk_10_00_432, pl08_unk_10_00_433, pl08_unk_10_00_434, pl08_unk_10_00_435, pl08_unk_10_00_436, pl08_unk_10_00_437,
	pl08_unk_10_00_438, pl08_unk_10_00_439, pl08_unk_10_00_440, pl08_unk_10_00_441, pl08_unk_10_00_442, pl08_unk_10_00_443,
	pl08_unk_10_00_444, pl08_unk_10_00_445, pl08_unk_10_00_446, pl08_unk_10_00_447, pl08_unk_10_00_448, pl08_unk_10_00_449,
	pl08_unk_10_00_450, pl08_unk_10_00_451, pl08_unk_10_00_452, pl08_unk_10_00_453, pl08_unk_10_00_454, pl08_unk_10_00_455,
	pl08_unk_10_00_456, pl08_unk_10_00_457, pl08_unk_10_00_458, pl08_unk_10_00_459, pl08_unk_10_00_460, pl08_unk_10_00_461,
	pl08_unk_10_00_462, pl08_unk_10_00_463, pl08_unk_10_00_464, pl08_unk_10_00_465, pl08_unk_10_00_466, pl08_unk_10_00_467,
	pl08_unk_10_00_468, pl08_unk_10_00_469, pl08_unk_10_00_470, pl08_unk_10_00_471, pl08_unk_10_00_472, pl08_unk_10_00_473,
	pl08_unk_10_00_474, pl08_unk_10_00_475, pl08_unk_10_00_476, pl08_unk_10_00_477, pl08_unk_10_00_478, pl08_unk_10_00_479,
	pl08_unk_10_00_480, pl08_unk_10_00_481, pl08_unk_10_00_482, pl08_unk_10_00_483, pl08_unk_10_00_484, pl08_unk_10_00_485,
	pl08_unk_10_00_486, pl08_unk_10_00_487, pl08_unk_10_00_488, pl08_unk_10_00_489, pl08_unk_10_00_490, pl08_unk_10_00_491,
	pl08_unk_10_00_492, pl08_unk_10_00_493, pl08_unk_10_00_494, pl08_unk_10_00_495, pl08_unk_10_00_496, pl08_unk_10_00_497,
	pl08_unk_10_00_498, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499,
	pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499, pl08_unk_10_00_499,
	pl08_unk_10_00_499, pl08_unk_10_00_499, 0,
};

const Sint32 pl08_unk_10_00_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   461,     -1 ),
};

const Sint32 pl08_unk_10_00_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   462,     -1 ),
};

const Sint32 pl08_unk_10_00_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   463,     -1 ),
};

const Sint32 pl08_unk_10_00_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1 ),
};

const Sint32 pl08_unk_10_00_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   465,     -1 ),
};

const Sint32 pl08_unk_10_00_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   466,     -1 ),
};

const Sint32 pl08_unk_10_00_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   467,     -1 ),
};

const Sint32 pl08_unk_10_00_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   475,     -1 ),
};

const Sint32 pl08_unk_10_00_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   476,     -1 ),
};

const Sint32 pl08_unk_10_00_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   477,     -1 ),
};

const Sint32 pl08_unk_10_00_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   478,     -1 ),
};

const Sint32 pl08_unk_10_00_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   479,     -1 ),
};

const Sint32 pl08_unk_10_00_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   480,     -1 ),
};

const Sint32 pl08_unk_10_00_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   481,     -1 ),
};

const Sint32 pl08_unk_10_00_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   482,     -1 ),
};

const Sint32 pl08_unk_10_00_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   483,     -1 ),
};

const Sint32 pl08_unk_10_00_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   484,     -1 ),
};

const Sint32 pl08_unk_10_00_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   485,     -1 ),
};

const Sint32 pl08_unk_10_00_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   486,     -1 ),
};

const Sint32 pl08_unk_10_00_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   487,     -1 ),
};

const Sint32 pl08_unk_10_00_22[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   488,     -1 ),
};

const Sint32 pl08_unk_10_00_23[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   489,     -1 ),
};

const Sint32 pl08_unk_10_00_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   490,     -1 ),
};

const Sint32 pl08_unk_10_00_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   491,     -1 ),
};

const Sint32 pl08_unk_10_00_26[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   492,     -1 ),
};

const Sint32 pl08_unk_10_00_27[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   829,     -1 ),
};

const Sint32 pl08_unk_10_00_28[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   830,     -1 ),
};

const Sint32 pl08_unk_10_00_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   831,     -1 ),
};

const Sint32 pl08_unk_10_00_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   832,     -1 ),
};

const Sint32 pl08_unk_10_00_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   833,     -1 ),
};

const Sint32 pl08_unk_10_00_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   834,     -1 ),
};

const Sint32 pl08_unk_10_00_33[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   835,     -1 ),
};

const Sint32 pl08_unk_10_00_34[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   838,     -1 ),
};

const Sint32 pl08_unk_10_00_35[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   839,     -1 ),
};

const Sint32 pl08_unk_10_00_36[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   840,     -1 ),
};

const Sint32 pl08_unk_10_00_37[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   841,     -1 ),
};

const Sint32 pl08_unk_10_00_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   848,     -1 ),
};

const Sint32 pl08_unk_10_00_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   849,     -1 ),
};

const Sint32 pl08_unk_10_00_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   850,     -1 ),
};

const Sint32 pl08_unk_10_00_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   851,     -1 ),
};

const Sint32 pl08_unk_10_00_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   852,     -1 ),
};

const Sint32 pl08_unk_10_00_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   853,     -1 ),
};

const Sint32 pl08_unk_10_00_45[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   844,     -1 ),
};

const Sint32 pl08_unk_10_00_46[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   845,     -1 ),
};

const Sint32 pl08_unk_10_00_47[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   846,     -1 ),
};

const Sint32 pl08_unk_10_00_48[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   856,     -1 ),
};

const Sint32 pl08_unk_10_00_49[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   857,     -1 ),
};

const Sint32 pl08_unk_10_00_50[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   858,     -1 ),
};

const Sint32 pl08_unk_10_00_51[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   862,     -1 ),
};

const Sint32 pl08_unk_10_00_52[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   863,     -1 ),
};

const Sint32 pl08_unk_10_00_53[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   493,     -1 ),
};

const Sint32 pl08_unk_10_00_54[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   494,     -1 ),
};

const Sint32 pl08_unk_10_00_55[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   495,     -1 ),
};

const Sint32 pl08_unk_10_00_56[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   496,     -1 ),
};

const Sint32 pl08_unk_10_00_57[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   497,     -1 ),
};

const Sint32 pl08_unk_10_00_58[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   498,     -1 ),
};

const Sint32 pl08_unk_10_00_59[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   499,     -1 ),
};

const Sint32 pl08_unk_10_00_60[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   500,     -1 ),
};

const Sint32 pl08_unk_10_00_61[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   501,     -1 ),
};

const Sint32 pl08_unk_10_00_62[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   502,     -1 ),
};

const Sint32 pl08_unk_10_00_63[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   503,     -1 ),
};

const Sint32 pl08_unk_10_00_64[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   516,     -1 ),
};

const Sint32 pl08_unk_10_00_65[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   517,     -1 ),
};

const Sint32 pl08_unk_10_00_66[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   521,     -1 ),
};

const Sint32 pl08_unk_10_00_67[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   522,     -1 ),
};

const Sint32 pl08_unk_10_00_68[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   622,     -1 ),
};

const Sint32 pl08_unk_10_00_69[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   623,     -1 ),
};

const Sint32 pl08_unk_10_00_70[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   767,     -1 ),
};

const Sint32 pl08_unk_10_00_71[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   768,     -1 ),
};

const Sint32 pl08_unk_10_00_72[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   769,     -1 ),
};

const Sint32 pl08_unk_10_00_73[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   770,     -1 ),
};

const Sint32 pl08_unk_10_00_74[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   771,     -1 ),
};

const Sint32 pl08_unk_10_00_75[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   515,     -1 ),
};

const Sint32 pl08_unk_10_00_76[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   508,     -1 ),
};

const Sint32 pl08_unk_10_00_77[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   509,     -1 ),
};

const Sint32 pl08_unk_10_00_78[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   510,     -1 ),
};

const Sint32 pl08_unk_10_00_79[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   511,     -1 ),
};

const Sint32 pl08_unk_10_00_80[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   512,     -1 ),
};

const Sint32 pl08_unk_10_00_81[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   513,     -1 ),
};

const Sint32 pl08_unk_10_00_82[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   557,     -1 ),
};

const Sint32 pl08_unk_10_00_83[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   558,     -1 ),
};

const Sint32 pl08_unk_10_00_84[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   559,     -1 ),
};

const Sint32 pl08_unk_10_00_85[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   560,     -1 ),
};

const Sint32 pl08_unk_10_00_86[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   668,     -1 ),
};

const Sint32 pl08_unk_10_00_87[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   669,     -1 ),
};

const Sint32 pl08_unk_10_00_88[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   712,     -1 ),
};

const Sint32 pl08_unk_10_00_89[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   713,     -1 ),
};

const Sint32 pl08_unk_10_00_90[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   714,     -1 ),
};

const Sint32 pl08_unk_10_00_91[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   670,     -1 ),
};

const Sint32 pl08_unk_10_00_92[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   671,     -1 ),
};

const Sint32 pl08_unk_10_00_93[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   672,     -1 ),
};

const Sint32 pl08_unk_10_00_94[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   673,     -1 ),
};

const Sint32 pl08_unk_10_00_95[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   674,     -1 ),
};

const Sint32 pl08_unk_10_00_96[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   715,     -1 ),
};

const Sint32 pl08_unk_10_00_97[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   716,     -1 ),
};

const Sint32 pl08_unk_10_00_98[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   717,     -1 ),
};

const Sint32 pl08_unk_10_00_99[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   718,     -1 ),
};

const Sint32 pl08_unk_10_00_100[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   742,     -1 ),
};

const Sint32 pl08_unk_10_00_101[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   743,     -1 ),
};

const Sint32 pl08_unk_10_00_102[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   744,     -1 ),
};

const Sint32 pl08_unk_10_00_103[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   745,     -1 ),
};

const Sint32 pl08_unk_10_00_104[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   746,     -1 ),
};

const Sint32 pl08_unk_10_00_105[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   747,     -1 ),
};

const Sint32 pl08_unk_10_00_106[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   780,     -1 ),
};

const Sint32 pl08_unk_10_00_107[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   781,     -1 ),
};

const Sint32 pl08_unk_10_00_108[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   782,     -1 ),
};

const Sint32 pl08_unk_10_00_109[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_110[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_111[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   783,     -1 ),
};

const Sint32 pl08_unk_10_00_112[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   784,     -1 ),
};

const Sint32 pl08_unk_10_00_113[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   785,     -1 ),
};

const Sint32 pl08_unk_10_00_114[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   786,     -1 ),
};

const Sint32 pl08_unk_10_00_115[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   787,     -1 ),
};

const Sint32 pl08_unk_10_00_116[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   788,     -1 ),
};

const Sint32 pl08_unk_10_00_117[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   789,     -1 ),
};

const Sint32 pl08_unk_10_00_118[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   790,     -1 ),
};

const Sint32 pl08_unk_10_00_119[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   791,     -1 ),
};

const Sint32 pl08_unk_10_00_120[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   796,     -1 ),
};

const Sint32 pl08_unk_10_00_121[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   797,     -1 ),
};

const Sint32 pl08_unk_10_00_122[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   798,     -1 ),
};

const Sint32 pl08_unk_10_00_123[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   799,     -1 ),
};

const Sint32 pl08_unk_10_00_124[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   800,     -1 ),
};

const Sint32 pl08_unk_10_00_125[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   772,     -1 ),
};

const Sint32 pl08_unk_10_00_126[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   773,     -1 ),
};

const Sint32 pl08_unk_10_00_127[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   774,     -1 ),
};

const Sint32 pl08_unk_10_00_128[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   775,     -1 ),
};

const Sint32 pl08_unk_10_00_129[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   776,     -1 ),
};

const Sint32 pl08_unk_10_00_130[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   777,     -1 ),
};

const Sint32 pl08_unk_10_00_131[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   778,     -1 ),
};

const Sint32 pl08_unk_10_00_132[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   779,     -1 ),
};

const Sint32 pl08_unk_10_00_133[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   804,     -1 ),
};

const Sint32 pl08_unk_10_00_134[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   805,     -1 ),
};

const Sint32 pl08_unk_10_00_135[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   806,     -1 ),
};

const Sint32 pl08_unk_10_00_136[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   807,     -1 ),
};

const Sint32 pl08_unk_10_00_137[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   808,     -1 ),
};

const Sint32 pl08_unk_10_00_138[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   809,     -1 ),
};

const Sint32 pl08_unk_10_00_139[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   748,     -1 ),
};

const Sint32 pl08_unk_10_00_140[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   749,     -1 ),
};

const Sint32 pl08_unk_10_00_141[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   750,     -1 ),
};

const Sint32 pl08_unk_10_00_142[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   751,     -1 ),
};

const Sint32 pl08_unk_10_00_143[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   752,     -1 ),
};

const Sint32 pl08_unk_10_00_144[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   753,     -1 ),
};

const Sint32 pl08_unk_10_00_145[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   754,     -1 ),
};

const Sint32 pl08_unk_10_00_146[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   755,     -1 ),
};

const Sint32 pl08_unk_10_00_147[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   756,     -1 ),
};

const Sint32 pl08_unk_10_00_148[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   757,     -1 ),
};

const Sint32 pl08_unk_10_00_149[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   758,     -1 ),
};

const Sint32 pl08_unk_10_00_150[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   759,     -1 ),
};

const Sint32 pl08_unk_10_00_151[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   702,     -1 ),
};

const Sint32 pl08_unk_10_00_152[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   703,     -1 ),
};

const Sint32 pl08_unk_10_00_153[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   704,     -1 ),
};

const Sint32 pl08_unk_10_00_154[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   704,     -1 ),
};

const Sint32 pl08_unk_10_00_155[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   604,     -1 ),
};

const Sint32 pl08_unk_10_00_156[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   605,     -1 ),
};

const Sint32 pl08_unk_10_00_157[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   606,     -1 ),
};

const Sint32 pl08_unk_10_00_158[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   607,     -1 ),
};

const Sint32 pl08_unk_10_00_159[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   608,     -1 ),
};

const Sint32 pl08_unk_10_00_160[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   609,     -1 ),
};

const Sint32 pl08_unk_10_00_161[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   610,     -1 ),
};

const Sint32 pl08_unk_10_00_162[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   689,     -1 ),
};

const Sint32 pl08_unk_10_00_163[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   690,     -1 ),
};

const Sint32 pl08_unk_10_00_164[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   723,     -1 ),
};

const Sint32 pl08_unk_10_00_165[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   724,     -1 ),
};

const Sint32 pl08_unk_10_00_166[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   725,     -1 ),
};

const Sint32 pl08_unk_10_00_167[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   700,     -1 ),
};

const Sint32 pl08_unk_10_00_168[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   701,     -1 ),
};

const Sint32 pl08_unk_10_00_169[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   697,     -1 ),
};

const Sint32 pl08_unk_10_00_170[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   698,     -1 ),
};

const Sint32 pl08_unk_10_00_171[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   699,     -1 ),
};

const Sint32 pl08_unk_10_00_172[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   727,     -1 ),
};

const Sint32 pl08_unk_10_00_173[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   728,     -1 ),
};

const Sint32 pl08_unk_10_00_174[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   683,     -1 ),
};

const Sint32 pl08_unk_10_00_175[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   684,     -1 ),
};

const Sint32 pl08_unk_10_00_176[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   719,     -1 ),
};

const Sint32 pl08_unk_10_00_177[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   720,     -1 ),
};

const Sint32 pl08_unk_10_00_178[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   721,     -1 ),
};

const Sint32 pl08_unk_10_00_179[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   722,     -1 ),
};

const Sint32 pl08_unk_10_00_180[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   685,     -1 ),
};

const Sint32 pl08_unk_10_00_181[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   686,     -1 ),
};

const Sint32 pl08_unk_10_00_182[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   687,     -1 ),
};

const Sint32 pl08_unk_10_00_183[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   695,     -1 ),
};

const Sint32 pl08_unk_10_00_184[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   696,     -1 ),
};

const Sint32 pl08_unk_10_00_185[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   760,     -1 ),
};

const Sint32 pl08_unk_10_00_186[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   761,     -1 ),
};

const Sint32 pl08_unk_10_00_187[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   762,     -1 ),
};

const Sint32 pl08_unk_10_00_188[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   763,     -1 ),
};

const Sint32 pl08_unk_10_00_189[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   764,     -1 ),
};

const Sint32 pl08_unk_10_00_190[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   765,     -1 ),
};

const Sint32 pl08_unk_10_00_191[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   766,     -1 ),
};

const Sint32 pl08_unk_10_00_192[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   705,     -1 ),
};

const Sint32 pl08_unk_10_00_193[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   706,     -1 ),
};

const Sint32 pl08_unk_10_00_194[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   707,     -1 ),
};

const Sint32 pl08_unk_10_00_195[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   708,     -1 ),
};

const Sint32 pl08_unk_10_00_196[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   709,     -1 ),
};

const Sint32 pl08_unk_10_00_197[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   710,     -1 ),
};

const Sint32 pl08_unk_10_00_198[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   711,     -1 ),
};

const Sint32 pl08_unk_10_00_199[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   504,     -1 ),
};

const Sint32 pl08_unk_10_00_200[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   505,     -1 ),
};

const Sint32 pl08_unk_10_00_201[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   506,     -1 ),
};

const Sint32 pl08_unk_10_00_202[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   507,     -1 ),
};

const Sint32 pl08_unk_10_00_203[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   468,     -1 ),
};

const Sint32 pl08_unk_10_00_204[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   469,     -1 ),
};

const Sint32 pl08_unk_10_00_205[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   470,     -1 ),
};

const Sint32 pl08_unk_10_00_206[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   471,     -1 ),
};

const Sint32 pl08_unk_10_00_207[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   472,     -1 ),
};

const Sint32 pl08_unk_10_00_208[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   473,     -1 ),
};

const Sint32 pl08_unk_10_00_209[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   474,     -1 ),
};

const Sint32 pl08_unk_10_00_210[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   810,     -1 ),
};

const Sint32 pl08_unk_10_00_211[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   811,     -1 ),
};

const Sint32 pl08_unk_10_00_212[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   812,     -1 ),
};

const Sint32 pl08_unk_10_00_213[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   813,     -1 ),
};

const Sint32 pl08_unk_10_00_214[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   814,     -1 ),
};

const Sint32 pl08_unk_10_00_215[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   815,     -1 ),
};

const Sint32 pl08_unk_10_00_216[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   816,     -1 ),
};

const Sint32 pl08_unk_10_00_217[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   817,     -1 ),
};

const Sint32 pl08_unk_10_00_218[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   726,     -1 ),
};

const Sint32 pl08_unk_10_00_219[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   691,     -1 ),
};

const Sint32 pl08_unk_10_00_220[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   692,     -1 ),
};

const Sint32 pl08_unk_10_00_221[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   693,     -1 ),
};

const Sint32 pl08_unk_10_00_222[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   694,     -1 ),
};

const Sint32 pl08_unk_10_00_223[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_224[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_225[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_226[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_227[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_228[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_229[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_230[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   836,     -1 ),
};

const Sint32 pl08_unk_10_00_231[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   837,     -1 ),
};

const Sint32 pl08_unk_10_00_232[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_233[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   854,     -1 ),
};

const Sint32 pl08_unk_10_00_234[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   855,     -1 ),
};

const Sint32 pl08_unk_10_00_235[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_236[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_237[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_238[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_239[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_240[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_241[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   584,     -1 ),
};

const Sint32 pl08_unk_10_00_242[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   585,     -1 ),
};

const Sint32 pl08_unk_10_00_243[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   586,     -1 ),
};

const Sint32 pl08_unk_10_00_244[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   587,     -1 ),
};

const Sint32 pl08_unk_10_00_245[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   588,     -1 ),
};

const Sint32 pl08_unk_10_00_246[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   589,     -1 ),
};

const Sint32 pl08_unk_10_00_247[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   590,     -1 ),
};

const Sint32 pl08_unk_10_00_248[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   611,     -1 ),
};

const Sint32 pl08_unk_10_00_249[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   612,     -1 ),
};

const Sint32 pl08_unk_10_00_250[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   613,     -1 ),
};

const Sint32 pl08_unk_10_00_251[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   614,     -1 ),
};

const Sint32 pl08_unk_10_00_252[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   615,     -1 ),
};

const Sint32 pl08_unk_10_00_253[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   616,     -1 ),
};

const Sint32 pl08_unk_10_00_254[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   617,     -1 ),
};

const Sint32 pl08_unk_10_00_255[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_256[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   618,     -1 ),
};

const Sint32 pl08_unk_10_00_257[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   591,     -1 ),
};

const Sint32 pl08_unk_10_00_258[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   584,     -1 ),
};

const Sint32 pl08_unk_10_00_259[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_260[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_261[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_262[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_263[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   816,     -1 ),
};

const Sint32 pl08_unk_10_00_264[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   817,     -1 ),
};

const Sint32 pl08_unk_10_00_265[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   581,     -1 ),
};

const Sint32 pl08_unk_10_00_266[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   820,     -1 ),
};

const Sint32 pl08_unk_10_00_267[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   821,     -1 ),
};

const Sint32 pl08_unk_10_00_268[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   826,     -1 ),
};

const Sint32 pl08_unk_10_00_269[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   827,     -1 ),
};

const Sint32 pl08_unk_10_00_270[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_271[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_272[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_273[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_274[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_275[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_276[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_277[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 pl08_unk_10_00_278[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   542,     -1 ),
};

const Sint32 pl08_unk_10_00_279[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   543,     -1 ),
};

const Sint32 pl08_unk_10_00_280[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   544,     -1 ),
};

const Sint32 pl08_unk_10_00_281[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   545,     -1 ),
};

const Sint32 pl08_unk_10_00_282[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   546,     -1 ),
};

const Sint32 pl08_unk_10_00_283[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   547,     -1 ),
};

const Sint32 pl08_unk_10_00_284[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   548,     -1 ),
};

const Sint32 pl08_unk_10_00_285[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   518,     -1 ),
};

const Sint32 pl08_unk_10_00_286[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   519,     -1 ),
};

const Sint32 pl08_unk_10_00_287[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   520,     -1 ),
};

const Sint32 pl08_unk_10_00_288[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   523,     -1 ),
};

const Sint32 pl08_unk_10_00_289[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   524,     -1 ),
};

const Sint32 pl08_unk_10_00_290[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   525,     -1 ),
};

const Sint32 pl08_unk_10_00_291[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   624,     -1 ),
};

const Sint32 pl08_unk_10_00_292[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   625,     -1 ),
};

const Sint32 pl08_unk_10_00_293[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   626,     -1 ),
};

const Sint32 pl08_unk_10_00_294[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_295[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_296[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_297[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_298[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_299[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_300[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_301[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_302[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_303[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_304[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_305[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_306[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_307[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_308[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_309[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_310[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_311[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_312[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_313[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_314[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_315[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_316[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_317[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_318[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   842,     -1 ),
};

const Sint32 pl08_unk_10_00_319[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   843,     -1 ),
};

const Sint32 pl08_unk_10_00_320[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_321[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_322[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   688,     -1 ),
};

const Sint32 pl08_unk_10_00_323[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   801,     -1 ),
};

const Sint32 pl08_unk_10_00_324[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   802,     -1 ),
};

const Sint32 pl08_unk_10_00_325[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   803,     -1 ),
};

const Sint32 pl08_unk_10_00_326[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   864,     -1 ),
};

const Sint32 pl08_unk_10_00_327[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   865,     -1 ),
};

const Sint32 pl08_unk_10_00_328[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   866,     -1 ),
};

const Sint32 pl08_unk_10_00_329[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   867,     -1 ),
};

const Sint32 pl08_unk_10_00_330[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   868,     -1 ),
};

const Sint32 pl08_unk_10_00_331[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   869,     -1 ),
};

const Sint32 pl08_unk_10_00_332[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   870,     -1 ),
};

const Sint32 pl08_unk_10_00_333[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   871,     -1 ),
};

const Sint32 pl08_unk_10_00_334[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   872,     -1 ),
};

const Sint32 pl08_unk_10_00_335[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   873,     -1 ),
};

const Sint32 pl08_unk_10_00_336[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   874,     -1 ),
};

const Sint32 pl08_unk_10_00_337[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   875,     -1 ),
};

const Sint32 pl08_unk_10_00_338[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   876,     -1 ),
};

const Sint32 pl08_unk_10_00_339[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   877,     -1 ),
};

const Sint32 pl08_unk_10_00_340[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   878,     -1 ),
};

const Sint32 pl08_unk_10_00_341[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   792,     -1 ),
};

const Sint32 pl08_unk_10_00_342[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   793,     -1 ),
};

const Sint32 pl08_unk_10_00_343[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   794,     -1 ),
};

const Sint32 pl08_unk_10_00_344[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   795,     -1 ),
};

const Sint32 pl08_unk_10_00_345[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   526,     -1 ),
};

const Sint32 pl08_unk_10_00_346[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   527,     -1 ),
};

const Sint32 pl08_unk_10_00_347[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   528,     -1 ),
};

const Sint32 pl08_unk_10_00_348[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   529,     -1 ),
};

const Sint32 pl08_unk_10_00_349[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   530,     -1 ),
};

const Sint32 pl08_unk_10_00_350[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   531,     -1 ),
};

const Sint32 pl08_unk_10_00_351[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   532,     -1 ),
};

const Sint32 pl08_unk_10_00_352[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   533,     -1 ),
};

const Sint32 pl08_unk_10_00_353[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   534,     -1 ),
};

const Sint32 pl08_unk_10_00_354[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   535,     -1 ),
};

const Sint32 pl08_unk_10_00_355[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   536,     -1 ),
};

const Sint32 pl08_unk_10_00_356[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   537,     -1 ),
};

const Sint32 pl08_unk_10_00_357[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   538,     -1 ),
};

const Sint32 pl08_unk_10_00_358[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   539,     -1 ),
};

const Sint32 pl08_unk_10_00_359[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   540,     -1 ),
};

const Sint32 pl08_unk_10_00_360[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   541,     -1 ),
};

const Sint32 pl08_unk_10_00_361[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   561,     -1 ),
};

const Sint32 pl08_unk_10_00_362[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   562,     -1 ),
};

const Sint32 pl08_unk_10_00_363[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   563,     -1 ),
};

const Sint32 pl08_unk_10_00_364[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   564,     -1 ),
};

const Sint32 pl08_unk_10_00_365[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   565,     -1 ),
};

const Sint32 pl08_unk_10_00_366[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   566,     -1 ),
};

const Sint32 pl08_unk_10_00_367[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   567,     -1 ),
};

const Sint32 pl08_unk_10_00_368[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   568,     -1 ),
};

const Sint32 pl08_unk_10_00_369[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   569,     -1 ),
};

const Sint32 pl08_unk_10_00_370[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1 ),
};

const Sint32 pl08_unk_10_00_371[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   571,     -1 ),
};

const Sint32 pl08_unk_10_00_372[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   572,     -1 ),
};

const Sint32 pl08_unk_10_00_373[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   573,     -1 ),
};

const Sint32 pl08_unk_10_00_374[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   574,     -1 ),
};

const Sint32 pl08_unk_10_00_375[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   575,     -1 ),
};

const Sint32 pl08_unk_10_00_376[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   576,     -1 ),
};

const Sint32 pl08_unk_10_00_377[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   577,     -1 ),
};

const Sint32 pl08_unk_10_00_378[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   578,     -1 ),
};

const Sint32 pl08_unk_10_00_379[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1 ),
};

const Sint32 pl08_unk_10_00_380[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   580,     -1 ),
};

const Sint32 pl08_unk_10_00_381[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   859,     -1 ),
};

const Sint32 pl08_unk_10_00_382[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   860,     -1 ),
};

const Sint32 pl08_unk_10_00_383[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   861,     -1 ),
};

const Sint32 pl08_unk_10_00_384[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_385[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   847,     -1 ),
};

const Sint32 pl08_unk_10_00_386[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   848,     -1 ),
};

const Sint32 pl08_unk_10_00_387[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   849,     -1 ),
};

const Sint32 pl08_unk_10_00_388[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   850,     -1 ),
};

const Sint32 pl08_unk_10_00_389[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   851,     -1 ),
};

const Sint32 pl08_unk_10_00_390[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   852,     -1 ),
};

const Sint32 pl08_unk_10_00_391[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   853,     -1 ),
};

const Sint32 pl08_unk_10_00_392[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   854,     -1 ),
};

const Sint32 pl08_unk_10_00_393[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   855,     -1 ),
};

const Sint32 pl08_unk_10_00_394[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   879,     -1 ),
};

const Sint32 pl08_unk_10_00_395[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   880,     -1 ),
};

const Sint32 pl08_unk_10_00_396[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   881,     -1 ),
};

const Sint32 pl08_unk_10_00_397[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   882,     -1 ),
};

const Sint32 pl08_unk_10_00_398[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   883,     -1 ),
};

const Sint32 pl08_unk_10_00_399[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   884,     -1 ),
};

const Sint32 pl08_unk_10_00_400[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   885,     -1 ),
};

const Sint32 pl08_unk_10_00_401[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   886,     -1 ),
};

const Sint32 pl08_unk_10_00_402[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   887,     -1 ),
};

const Sint32 pl08_unk_10_00_403[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   888,     -1 ),
};

const Sint32 pl08_unk_10_00_404[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   889,     -1 ),
};

const Sint32 pl08_unk_10_00_405[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   549,     -1 ),
};

const Sint32 pl08_unk_10_00_406[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   550,     -1 ),
};

const Sint32 pl08_unk_10_00_407[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   551,     -1 ),
};

const Sint32 pl08_unk_10_00_408[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   552,     -1 ),
};

const Sint32 pl08_unk_10_00_409[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   553,     -1 ),
};

const Sint32 pl08_unk_10_00_410[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   554,     -1 ),
};

const Sint32 pl08_unk_10_00_411[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   555,     -1 ),
};

const Sint32 pl08_unk_10_00_412[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   556,     -1 ),
};

const Sint32 pl08_unk_10_00_413[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   729,     -1 ),
};

const Sint32 pl08_unk_10_00_414[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   730,     -1 ),
};

const Sint32 pl08_unk_10_00_415[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   731,     -1 ),
};

const Sint32 pl08_unk_10_00_416[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   732,     -1 ),
};

const Sint32 pl08_unk_10_00_417[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   733,     -1 ),
};

const Sint32 pl08_unk_10_00_418[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   734,     -1 ),
};

const Sint32 pl08_unk_10_00_419[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   735,     -1 ),
};

const Sint32 pl08_unk_10_00_420[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   736,     -1 ),
};

const Sint32 pl08_unk_10_00_421[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   737,     -1 ),
};

const Sint32 pl08_unk_10_00_422[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   738,     -1 ),
};

const Sint32 pl08_unk_10_00_423[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   739,     -1 ),
};

const Sint32 pl08_unk_10_00_424[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   740,     -1 ),
};

const Sint32 pl08_unk_10_00_425[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   741,     -1 ),
};

const Sint32 pl08_unk_10_00_426[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   627,     -1 ),
};

const Sint32 pl08_unk_10_00_427[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   628,     -1 ),
};

const Sint32 pl08_unk_10_00_428[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   629,     -1 ),
};

const Sint32 pl08_unk_10_00_429[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   630,     -1 ),
};

const Sint32 pl08_unk_10_00_430[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   631,     -1 ),
};

const Sint32 pl08_unk_10_00_431[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   632,     -1 ),
};

const Sint32 pl08_unk_10_00_432[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   633,     -1 ),
};

const Sint32 pl08_unk_10_00_433[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   634,     -1 ),
};

const Sint32 pl08_unk_10_00_434[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   635,     -1 ),
};

const Sint32 pl08_unk_10_00_435[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   636,     -1 ),
};

const Sint32 pl08_unk_10_00_436[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   637,     -1 ),
};

const Sint32 pl08_unk_10_00_437[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   638,     -1 ),
};

const Sint32 pl08_unk_10_00_438[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   639,     -1 ),
};

const Sint32 pl08_unk_10_00_439[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   640,     -1 ),
};

const Sint32 pl08_unk_10_00_440[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   641,     -1 ),
};

const Sint32 pl08_unk_10_00_441[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   642,     -1 ),
};

const Sint32 pl08_unk_10_00_442[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   591,     -1 ),
};

const Sint32 pl08_unk_10_00_443[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   592,     -1 ),
};

const Sint32 pl08_unk_10_00_444[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   593,     -1 ),
};

const Sint32 pl08_unk_10_00_445[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   594,     -1 ),
};

const Sint32 pl08_unk_10_00_446[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   595,     -1 ),
};

const Sint32 pl08_unk_10_00_447[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   596,     -1 ),
};

const Sint32 pl08_unk_10_00_448[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   597,     -1 ),
};

const Sint32 pl08_unk_10_00_449[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   598,     -1 ),
};

const Sint32 pl08_unk_10_00_450[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   599,     -1 ),
};

const Sint32 pl08_unk_10_00_451[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   600,     -1 ),
};

const Sint32 pl08_unk_10_00_452[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   601,     -1 ),
};

const Sint32 pl08_unk_10_00_453[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   602,     -1 ),
};

const Sint32 pl08_unk_10_00_454[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   603,     -1 ),
};

const Sint32 pl08_unk_10_00_455[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   647,     -1 ),
};

const Sint32 pl08_unk_10_00_456[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   648,     -1 ),
};

const Sint32 pl08_unk_10_00_457[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   649,     -1 ),
};

const Sint32 pl08_unk_10_00_458[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   650,     -1 ),
};

const Sint32 pl08_unk_10_00_459[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   651,     -1 ),
};

const Sint32 pl08_unk_10_00_460[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   652,     -1 ),
};

const Sint32 pl08_unk_10_00_461[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   653,     -1 ),
};

const Sint32 pl08_unk_10_00_462[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   654,     -1 ),
};

const Sint32 pl08_unk_10_00_463[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   655,     -1 ),
};

const Sint32 pl08_unk_10_00_464[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   656,     -1 ),
};

const Sint32 pl08_unk_10_00_465[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   657,     -1 ),
};

const Sint32 pl08_unk_10_00_466[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   658,     -1 ),
};

const Sint32 pl08_unk_10_00_467[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   643,     -1 ),
};

const Sint32 pl08_unk_10_00_468[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   644,     -1 ),
};

const Sint32 pl08_unk_10_00_469[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   645,     -1 ),
};

const Sint32 pl08_unk_10_00_470[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   646,     -1 ),
};

const Sint32 pl08_unk_10_00_471[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   618,     -1 ),
};

const Sint32 pl08_unk_10_00_472[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   619,     -1 ),
};

const Sint32 pl08_unk_10_00_473[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   620,     -1 ),
};

const Sint32 pl08_unk_10_00_474[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   621,     -1 ),
};

const Sint32 pl08_unk_10_00_475[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   581,     -1 ),
};

const Sint32 pl08_unk_10_00_476[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   582,     -1 ),
};

const Sint32 pl08_unk_10_00_477[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   583,     -1 ),
};

const Sint32 pl08_unk_10_00_478[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   659,     -1 ),
};

const Sint32 pl08_unk_10_00_479[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   660,     -1 ),
};

const Sint32 pl08_unk_10_00_480[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   661,     -1 ),
};

const Sint32 pl08_unk_10_00_481[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   662,     -1 ),
};

const Sint32 pl08_unk_10_00_482[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   663,     -1 ),
};

const Sint32 pl08_unk_10_00_483[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   664,     -1 ),
};

const Sint32 pl08_unk_10_00_484[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   665,     -1 ),
};

const Sint32 pl08_unk_10_00_485[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   666,     -1 ),
};

const Sint32 pl08_unk_10_00_486[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   667,     -1 ),
};

const Sint32 pl08_unk_10_00_487[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   890,     -1 ),
};

const Sint32 pl08_unk_10_00_488[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   891,     -1 ),
};

const Sint32 pl08_unk_10_00_489[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_490[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_00_491[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   675,     -1 ),
};

const Sint32 pl08_unk_10_00_492[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   676,     -1 ),
};

const Sint32 pl08_unk_10_00_493[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   677,     -1 ),
};

const Sint32 pl08_unk_10_00_494[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   678,     -1 ),
};

const Sint32 pl08_unk_10_00_495[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   679,     -1 ),
};

const Sint32 pl08_unk_10_00_496[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   680,     -1 ),
};

const Sint32 pl08_unk_10_00_497[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   681,     -1 ),
};

const Sint32 pl08_unk_10_00_498[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   682,     -1 ),
};

const Sint32 pl08_unk_10_00_499[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   460,     -1 ),
};

const Sint32 *const pl08_unk_10_01[] = {
	pl08_unk_10_01_00, pl08_unk_10_01_01, pl08_unk_10_01_02, pl08_unk_10_01_03, pl08_unk_10_01_04, pl08_unk_10_01_05,
	pl08_unk_10_01_06, pl08_unk_10_01_07, pl08_unk_10_01_08, pl08_unk_10_01_09, pl08_unk_10_01_10, pl08_unk_10_01_11,
	pl08_unk_10_01_12, pl08_unk_10_01_13, pl08_unk_10_01_14, pl08_unk_10_01_15, pl08_unk_10_01_16, pl08_unk_10_01_17,
	pl08_unk_10_01_18, pl08_unk_10_01_19, pl08_unk_10_01_20, pl08_unk_10_01_21, pl08_unk_10_01_22, pl08_unk_10_01_23,
	pl08_unk_10_01_24, pl08_unk_10_01_25, pl08_unk_10_01_26, pl08_unk_10_01_27, pl08_unk_10_01_28, pl08_unk_10_01_29,
	pl08_unk_10_01_30, pl08_unk_10_01_31, pl08_unk_10_01_32, pl08_unk_10_01_33, pl08_unk_10_01_34, pl08_unk_10_01_35,
	pl08_unk_10_01_36, pl08_unk_10_01_37, pl08_unk_10_01_38, pl08_unk_10_01_39, pl08_unk_10_01_40, pl08_unk_10_01_41,
	pl08_unk_10_01_42, pl08_unk_10_01_43, pl08_unk_10_01_44, pl08_unk_10_01_45, pl08_unk_10_01_46, pl08_unk_10_01_47,
	pl08_unk_10_01_48, pl08_unk_10_01_49, pl08_unk_10_01_50, pl08_unk_10_01_51, pl08_unk_10_01_52, pl08_unk_10_01_53,
	pl08_unk_10_01_54, pl08_unk_10_01_55, pl08_unk_10_01_56, pl08_unk_10_01_57, pl08_unk_10_01_58, pl08_unk_10_01_59,
	pl08_unk_10_01_60, pl08_unk_10_01_61, pl08_unk_10_01_62, pl08_unk_10_01_63, pl08_unk_10_01_64, pl08_unk_10_01_65,
	pl08_unk_10_01_66, pl08_unk_10_01_67, pl08_unk_10_01_68, pl08_unk_10_01_69, pl08_unk_10_01_70, pl08_unk_10_01_71,
	pl08_unk_10_01_72, pl08_unk_10_01_73, pl08_unk_10_01_74, pl08_unk_10_01_75, pl08_unk_10_01_76, pl08_unk_10_01_77,
	pl08_unk_10_01_78, pl08_unk_10_01_79, pl08_unk_10_01_80, pl08_unk_10_01_81, pl08_unk_10_01_82, pl08_unk_10_01_83,
	pl08_unk_10_01_84, pl08_unk_10_01_85, pl08_unk_10_01_86, pl08_unk_10_01_87, pl08_unk_10_01_88, pl08_unk_10_01_89,
	pl08_unk_10_01_90, pl08_unk_10_01_91, pl08_unk_10_01_92, pl08_unk_10_01_93, pl08_unk_10_01_94, pl08_unk_10_01_95,
	pl08_unk_10_01_96, pl08_unk_10_01_97, pl08_unk_10_01_98, pl08_unk_10_01_99, pl08_unk_10_01_100, pl08_unk_10_01_101,
	pl08_unk_10_01_102, pl08_unk_10_01_103, pl08_unk_10_01_104, pl08_unk_10_01_105, pl08_unk_10_01_106, pl08_unk_10_01_107,
	pl08_unk_10_01_108, pl08_unk_10_01_109, pl08_unk_10_01_110, pl08_unk_10_01_111, pl08_unk_10_01_112, pl08_unk_10_01_113,
	pl08_unk_10_01_114, pl08_unk_10_01_115, pl08_unk_10_01_116, pl08_unk_10_01_117, pl08_unk_10_01_118, pl08_unk_10_01_119,
	pl08_unk_10_01_120, pl08_unk_10_01_121, pl08_unk_10_01_122, pl08_unk_10_01_123, pl08_unk_10_01_124, pl08_unk_10_01_125,
	pl08_unk_10_01_126, pl08_unk_10_01_127, pl08_unk_10_01_128, pl08_unk_10_01_129, pl08_unk_10_01_130, pl08_unk_10_01_131,
	pl08_unk_10_01_132, pl08_unk_10_01_133, pl08_unk_10_01_134, pl08_unk_10_01_135, pl08_unk_10_01_136, pl08_unk_10_01_137,
	pl08_unk_10_01_138, pl08_unk_10_01_139, pl08_unk_10_01_140, pl08_unk_10_01_141, pl08_unk_10_01_142, pl08_unk_10_01_143,
	pl08_unk_10_01_144, pl08_unk_10_01_145, pl08_unk_10_01_146, pl08_unk_10_01_147, pl08_unk_10_01_148, pl08_unk_10_01_149,
	pl08_unk_10_01_150, pl08_unk_10_01_151, pl08_unk_10_01_152, pl08_unk_10_01_153, pl08_unk_10_01_154, pl08_unk_10_01_155,
	pl08_unk_10_01_156, pl08_unk_10_01_157, pl08_unk_10_01_158, pl08_unk_10_01_159, pl08_unk_10_01_160, pl08_unk_10_01_161,
	pl08_unk_10_01_162, pl08_unk_10_01_163, pl08_unk_10_01_164, pl08_unk_10_01_165, pl08_unk_10_01_166, pl08_unk_10_01_167,
	pl08_unk_10_01_168, pl08_unk_10_01_169, pl08_unk_10_01_170, pl08_unk_10_01_171, pl08_unk_10_01_172, pl08_unk_10_01_173,
	pl08_unk_10_01_174, pl08_unk_10_01_175, pl08_unk_10_01_176, pl08_unk_10_01_177, pl08_unk_10_01_178, pl08_unk_10_01_179,
	pl08_unk_10_01_180, pl08_unk_10_01_181, pl08_unk_10_01_182, pl08_unk_10_01_183, pl08_unk_10_01_184, pl08_unk_10_01_185,
	pl08_unk_10_01_186, pl08_unk_10_01_187, pl08_unk_10_01_188, pl08_unk_10_01_189, pl08_unk_10_01_190, pl08_unk_10_01_191,
	pl08_unk_10_01_192, pl08_unk_10_01_193, pl08_unk_10_01_194, pl08_unk_10_01_195, pl08_unk_10_01_196, pl08_unk_10_01_197,
	pl08_unk_10_01_198, pl08_unk_10_01_199, pl08_unk_10_01_200, pl08_unk_10_01_201, pl08_unk_10_01_202, pl08_unk_10_01_203,
	pl08_unk_10_01_204, pl08_unk_10_01_205, pl08_unk_10_01_206, pl08_unk_10_01_207, pl08_unk_10_01_208, pl08_unk_10_01_209,
	pl08_unk_10_01_210, pl08_unk_10_01_211, pl08_unk_10_01_212, pl08_unk_10_01_213, pl08_unk_10_01_214, pl08_unk_10_01_215,
	pl08_unk_10_01_216, pl08_unk_10_01_217, pl08_unk_10_01_218, pl08_unk_10_01_219, pl08_unk_10_01_220, pl08_unk_10_01_221,
	pl08_unk_10_01_222, pl08_unk_10_01_223, pl08_unk_10_01_224, pl08_unk_10_01_225, pl08_unk_10_01_226, pl08_unk_10_01_227,
	pl08_unk_10_01_228, pl08_unk_10_01_229, pl08_unk_10_01_230, pl08_unk_10_01_231, pl08_unk_10_01_232, pl08_unk_10_01_233,
	pl08_unk_10_01_234, pl08_unk_10_01_235, pl08_unk_10_01_236, pl08_unk_10_01_237, pl08_unk_10_01_238, pl08_unk_10_01_239,
	pl08_unk_10_01_240, pl08_unk_10_01_241, pl08_unk_10_01_242, pl08_unk_10_01_243, pl08_unk_10_01_244, pl08_unk_10_01_245,
	pl08_unk_10_01_246, pl08_unk_10_01_247, pl08_unk_10_01_248, pl08_unk_10_01_249, pl08_unk_10_01_250, pl08_unk_10_01_251,
	pl08_unk_10_01_252, pl08_unk_10_01_253, pl08_unk_10_01_254, pl08_unk_10_01_255, pl08_unk_10_01_256, pl08_unk_10_01_257,
	pl08_unk_10_01_258, pl08_unk_10_01_259, pl08_unk_10_01_260, pl08_unk_10_01_261, pl08_unk_10_01_262, pl08_unk_10_01_263,
	pl08_unk_10_01_264, pl08_unk_10_01_265, pl08_unk_10_01_266, pl08_unk_10_01_267, pl08_unk_10_01_268, pl08_unk_10_01_269,
	pl08_unk_10_01_270, pl08_unk_10_01_271, pl08_unk_10_01_272, pl08_unk_10_01_273, pl08_unk_10_01_274, pl08_unk_10_01_275,
	pl08_unk_10_01_276, pl08_unk_10_01_277, pl08_unk_10_01_278, pl08_unk_10_01_279, pl08_unk_10_01_280, pl08_unk_10_01_281,
	pl08_unk_10_01_282, pl08_unk_10_01_283, pl08_unk_10_01_284, pl08_unk_10_01_285, pl08_unk_10_01_286, pl08_unk_10_01_287,
	pl08_unk_10_01_288, pl08_unk_10_01_289, pl08_unk_10_01_290, pl08_unk_10_01_291, pl08_unk_10_01_292, pl08_unk_10_01_293,
	pl08_unk_10_01_294, pl08_unk_10_01_295, pl08_unk_10_01_296, pl08_unk_10_01_297, pl08_unk_10_01_298, pl08_unk_10_01_299,
	pl08_unk_10_01_300, pl08_unk_10_01_301, pl08_unk_10_01_302, pl08_unk_10_01_303, pl08_unk_10_01_304, pl08_unk_10_01_305,
	pl08_unk_10_01_306, pl08_unk_10_01_307, pl08_unk_10_01_308, pl08_unk_10_01_309, pl08_unk_10_01_310, pl08_unk_10_01_311,
	pl08_unk_10_01_312, pl08_unk_10_01_313, pl08_unk_10_01_314, pl08_unk_10_01_315, pl08_unk_10_01_316, pl08_unk_10_01_317,
	pl08_unk_10_01_318, pl08_unk_10_01_319, pl08_unk_10_01_320, pl08_unk_10_01_321, pl08_unk_10_01_322, pl08_unk_10_01_323,
	pl08_unk_10_01_324, pl08_unk_10_01_325, pl08_unk_10_01_326, pl08_unk_10_01_327, pl08_unk_10_01_328, pl08_unk_10_01_329,
	pl08_unk_10_01_330, pl08_unk_10_01_331, pl08_unk_10_01_332, pl08_unk_10_01_333, pl08_unk_10_01_334, pl08_unk_10_01_335,
	pl08_unk_10_01_336, pl08_unk_10_01_337, pl08_unk_10_01_338, pl08_unk_10_01_339, pl08_unk_10_01_340, pl08_unk_10_01_341,
	pl08_unk_10_01_342, pl08_unk_10_01_343, pl08_unk_10_01_344, pl08_unk_10_01_345, pl08_unk_10_01_346, pl08_unk_10_01_347,
	pl08_unk_10_01_348, pl08_unk_10_01_349, pl08_unk_10_01_350, pl08_unk_10_01_351, pl08_unk_10_01_352, pl08_unk_10_01_353,
	pl08_unk_10_01_354, pl08_unk_10_01_355, pl08_unk_10_01_356, pl08_unk_10_01_357, pl08_unk_10_01_358, pl08_unk_10_01_359,
	pl08_unk_10_01_360, pl08_unk_10_01_361, pl08_unk_10_01_362, pl08_unk_10_01_363, pl08_unk_10_01_364, pl08_unk_10_01_365,
	pl08_unk_10_01_366, pl08_unk_10_01_367, pl08_unk_10_01_368, pl08_unk_10_01_369, pl08_unk_10_01_370, pl08_unk_10_01_371,
	pl08_unk_10_01_372, pl08_unk_10_01_373, pl08_unk_10_01_374, pl08_unk_10_01_375, pl08_unk_10_01_376, pl08_unk_10_01_377,
	pl08_unk_10_01_378, pl08_unk_10_01_379, pl08_unk_10_01_380, pl08_unk_10_01_381, pl08_unk_10_01_382, pl08_unk_10_01_383,
	pl08_unk_10_01_384, pl08_unk_10_01_385, pl08_unk_10_01_386, pl08_unk_10_01_387, pl08_unk_10_01_388, pl08_unk_10_01_389,
	pl08_unk_10_01_390, pl08_unk_10_01_391, pl08_unk_10_01_392, pl08_unk_10_01_393, pl08_unk_10_01_394, pl08_unk_10_01_395,
	pl08_unk_10_01_396, pl08_unk_10_01_397, pl08_unk_10_01_398, pl08_unk_10_01_399, pl08_unk_10_01_400, pl08_unk_10_01_401,
	pl08_unk_10_01_402, pl08_unk_10_01_403, pl08_unk_10_01_404, pl08_unk_10_01_405, pl08_unk_10_01_406, pl08_unk_10_01_407,
	pl08_unk_10_01_408, pl08_unk_10_01_409, pl08_unk_10_01_410, pl08_unk_10_01_411, pl08_unk_10_01_412, pl08_unk_10_01_413,
	pl08_unk_10_01_414, pl08_unk_10_01_415, pl08_unk_10_01_416, pl08_unk_10_01_417, pl08_unk_10_01_418, pl08_unk_10_01_419,
	pl08_unk_10_01_420, pl08_unk_10_01_421, pl08_unk_10_01_422, pl08_unk_10_01_423, pl08_unk_10_01_424, pl08_unk_10_01_425,
	pl08_unk_10_01_426, pl08_unk_10_01_427, pl08_unk_10_01_428, pl08_unk_10_01_429, pl08_unk_10_01_430, pl08_unk_10_01_431,
	pl08_unk_10_01_432, pl08_unk_10_01_433, pl08_unk_10_01_434, pl08_unk_10_01_435, pl08_unk_10_01_436, pl08_unk_10_01_437,
	pl08_unk_10_01_438, pl08_unk_10_01_439, pl08_unk_10_01_440, pl08_unk_10_01_441, pl08_unk_10_01_442, pl08_unk_10_01_443,
	pl08_unk_10_01_444, pl08_unk_10_01_445, pl08_unk_10_01_446, pl08_unk_10_01_447, pl08_unk_10_01_448, pl08_unk_10_01_449,
	pl08_unk_10_01_450, pl08_unk_10_01_451, pl08_unk_10_01_452, pl08_unk_10_01_453, pl08_unk_10_01_454, pl08_unk_10_01_455,
	pl08_unk_10_01_456, pl08_unk_10_01_457, pl08_unk_10_01_458, pl08_unk_10_01_459, pl08_unk_10_01_460, pl08_unk_10_01_461,
	pl08_unk_10_01_462, pl08_unk_10_01_463, pl08_unk_10_01_464, pl08_unk_10_01_465, pl08_unk_10_01_466, pl08_unk_10_01_467,
	pl08_unk_10_01_468, pl08_unk_10_01_469, pl08_unk_10_01_470, pl08_unk_10_01_471, pl08_unk_10_01_472, pl08_unk_10_01_473,
	pl08_unk_10_01_474, pl08_unk_10_01_475, pl08_unk_10_01_476, pl08_unk_10_01_477, pl08_unk_10_01_478, pl08_unk_10_01_479,
	pl08_unk_10_01_480, pl08_unk_10_01_481, pl08_unk_10_01_482, pl08_unk_10_01_483, pl08_unk_10_01_484, pl08_unk_10_01_485,
	pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485,
	pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485,
	pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485,
	pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485, pl08_unk_10_01_485,
	pl08_unk_10_01_485, pl08_unk_10_01_485, 0,
};

const Sint32 pl08_unk_10_01_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl08_unk_10_01_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    35,     -1 ),
};

const Sint32 pl08_unk_10_01_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl08_unk_10_01_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl08_unk_10_01_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    43,     -1 ),
};

const Sint32 pl08_unk_10_01_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl08_unk_10_01_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    45,     -1 ),
};

const Sint32 pl08_unk_10_01_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    46,     -1 ),
};

const Sint32 pl08_unk_10_01_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    47,     -1 ),
};

const Sint32 pl08_unk_10_01_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl08_unk_10_01_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    49,     -1 ),
};

const Sint32 pl08_unk_10_01_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    50,     -1 ),
};

const Sint32 pl08_unk_10_01_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    51,     -1 ),
};

const Sint32 pl08_unk_10_01_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    52,     -1 ),
};

const Sint32 pl08_unk_10_01_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    53,     -1 ),
};

const Sint32 pl08_unk_10_01_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl08_unk_10_01_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    55,     -1 ),
};

const Sint32 pl08_unk_10_01_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    56,     -1 ),
};

const Sint32 pl08_unk_10_01_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    57,     -1 ),
};

const Sint32 pl08_unk_10_01_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    58,     -1 ),
};

const Sint32 pl08_unk_10_01_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    59,     -1 ),
};

const Sint32 pl08_unk_10_01_22[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    60,     -1 ),
};

const Sint32 pl08_unk_10_01_23[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   387,     -1 ),
};

const Sint32 pl08_unk_10_01_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   388,     -1 ),
};

const Sint32 pl08_unk_10_01_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   389,     -1 ),
};

const Sint32 pl08_unk_10_01_26[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   390,     -1 ),
};

const Sint32 pl08_unk_10_01_27[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   391,     -1 ),
};

const Sint32 pl08_unk_10_01_28[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   392,     -1 ),
};

const Sint32 pl08_unk_10_01_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   393,     -1 ),
};

const Sint32 pl08_unk_10_01_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   396,     -1 ),
};

const Sint32 pl08_unk_10_01_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   397,     -1 ),
};

const Sint32 pl08_unk_10_01_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   398,     -1 ),
};

const Sint32 pl08_unk_10_01_33[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   399,     -1 ),
};

const Sint32 pl08_unk_10_01_34[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_35[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   406,     -1 ),
};

const Sint32 pl08_unk_10_01_36[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   407,     -1 ),
};

const Sint32 pl08_unk_10_01_37[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   408,     -1 ),
};

const Sint32 pl08_unk_10_01_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   409,     -1 ),
};

const Sint32 pl08_unk_10_01_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   410,     -1 ),
};

const Sint32 pl08_unk_10_01_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   411,     -1 ),
};

const Sint32 pl08_unk_10_01_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   402,     -1 ),
};

const Sint32 pl08_unk_10_01_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   403,     -1 ),
};

const Sint32 pl08_unk_10_01_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   404,     -1 ),
};

const Sint32 pl08_unk_10_01_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   414,     -1 ),
};

const Sint32 pl08_unk_10_01_45[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   415,     -1 ),
};

const Sint32 pl08_unk_10_01_46[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   416,     -1 ),
};

const Sint32 pl08_unk_10_01_47[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   421,     -1 ),
};

const Sint32 pl08_unk_10_01_48[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1 ),
};

const Sint32 pl08_unk_10_01_49[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    61,     -1 ),
};

const Sint32 pl08_unk_10_01_50[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    62,     -1 ),
};

const Sint32 pl08_unk_10_01_51[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    63,     -1 ),
};

const Sint32 pl08_unk_10_01_52[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    64,     -1 ),
};

const Sint32 pl08_unk_10_01_53[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    65,     -1 ),
};

const Sint32 pl08_unk_10_01_54[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    66,     -1 ),
};

const Sint32 pl08_unk_10_01_55[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    67,     -1 ),
};

const Sint32 pl08_unk_10_01_56[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    68,     -1 ),
};

const Sint32 pl08_unk_10_01_57[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl08_unk_10_01_58[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl08_unk_10_01_59[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl08_unk_10_01_60[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    88,     -1 ),
};

const Sint32 pl08_unk_10_01_61[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    89,     -1 ),
};

const Sint32 pl08_unk_10_01_62[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    93,     -1 ),
};

const Sint32 pl08_unk_10_01_63[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl08_unk_10_01_64[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   198,     -1 ),
};

const Sint32 pl08_unk_10_01_65[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   199,     -1 ),
};

const Sint32 pl08_unk_10_01_66[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   335,     -1 ),
};

const Sint32 pl08_unk_10_01_67[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   336,     -1 ),
};

const Sint32 pl08_unk_10_01_68[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   337,     -1 ),
};

const Sint32 pl08_unk_10_01_69[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   338,     -1 ),
};

const Sint32 pl08_unk_10_01_70[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   339,     -1 ),
};

const Sint32 pl08_unk_10_01_71[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    87,     -1 ),
};

const Sint32 pl08_unk_10_01_72[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    81,     -1 ),
};

const Sint32 pl08_unk_10_01_73[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    82,     -1 ),
};

const Sint32 pl08_unk_10_01_74[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    83,     -1 ),
};

const Sint32 pl08_unk_10_01_75[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    84,     -1 ),
};

const Sint32 pl08_unk_10_01_76[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    85,     -1 ),
};

const Sint32 pl08_unk_10_01_77[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    86,     -1 ),
};

const Sint32 pl08_unk_10_01_78[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   133,     -1 ),
};

const Sint32 pl08_unk_10_01_79[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   134,     -1 ),
};

const Sint32 pl08_unk_10_01_80[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   135,     -1 ),
};

const Sint32 pl08_unk_10_01_81[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   136,     -1 ),
};

const Sint32 pl08_unk_10_01_82[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   235,     -1 ),
};

const Sint32 pl08_unk_10_01_83[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   236,     -1 ),
};

const Sint32 pl08_unk_10_01_84[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   278,     -1 ),
};

const Sint32 pl08_unk_10_01_85[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   279,     -1 ),
};

const Sint32 pl08_unk_10_01_86[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   280,     -1 ),
};

const Sint32 pl08_unk_10_01_87[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   237,     -1 ),
};

const Sint32 pl08_unk_10_01_88[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   238,     -1 ),
};

const Sint32 pl08_unk_10_01_89[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   239,     -1 ),
};

const Sint32 pl08_unk_10_01_90[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   240,     -1 ),
};

const Sint32 pl08_unk_10_01_91[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   241,     -1 ),
};

const Sint32 pl08_unk_10_01_92[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   242,     -1 ),
};

const Sint32 pl08_unk_10_01_93[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   281,     -1 ),
};

const Sint32 pl08_unk_10_01_94[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   282,     -1 ),
};

const Sint32 pl08_unk_10_01_95[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   283,     -1 ),
};

const Sint32 pl08_unk_10_01_96[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   284,     -1 ),
};

const Sint32 pl08_unk_10_01_97[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   308,     -1 ),
};

const Sint32 pl08_unk_10_01_98[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   309,     -1 ),
};

const Sint32 pl08_unk_10_01_99[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   310,     -1 ),
};

const Sint32 pl08_unk_10_01_100[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   311,     -1 ),
};

const Sint32 pl08_unk_10_01_101[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   312,     -1 ),
};

const Sint32 pl08_unk_10_01_102[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   313,     -1 ),
};

const Sint32 pl08_unk_10_01_103[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   348,     -1 ),
};

const Sint32 pl08_unk_10_01_104[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   349,     -1 ),
};

const Sint32 pl08_unk_10_01_105[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   350,     -1 ),
};

const Sint32 pl08_unk_10_01_106[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   351,     -1 ),
};

const Sint32 pl08_unk_10_01_107[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   352,     -1 ),
};

const Sint32 pl08_unk_10_01_108[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   353,     -1 ),
};

const Sint32 pl08_unk_10_01_109[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   354,     -1 ),
};

const Sint32 pl08_unk_10_01_110[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   355,     -1 ),
};

const Sint32 pl08_unk_10_01_111[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   356,     -1 ),
};

const Sint32 pl08_unk_10_01_112[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   357,     -1 ),
};

const Sint32 pl08_unk_10_01_113[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   358,     -1 ),
};

const Sint32 pl08_unk_10_01_114[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   359,     -1 ),
};

const Sint32 pl08_unk_10_01_115[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   360,     -1 ),
};

const Sint32 pl08_unk_10_01_116[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   361,     -1 ),
};

const Sint32 pl08_unk_10_01_117[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   362,     -1 ),
};

const Sint32 pl08_unk_10_01_118[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   365,     -1 ),
};

const Sint32 pl08_unk_10_01_119[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   366,     -1 ),
};

const Sint32 pl08_unk_10_01_120[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   367,     -1 ),
};

const Sint32 pl08_unk_10_01_121[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   368,     -1 ),
};

const Sint32 pl08_unk_10_01_122[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   369,     -1 ),
};

const Sint32 pl08_unk_10_01_123[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   340,     -1 ),
};

const Sint32 pl08_unk_10_01_124[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   341,     -1 ),
};

const Sint32 pl08_unk_10_01_125[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   342,     -1 ),
};

const Sint32 pl08_unk_10_01_126[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   343,     -1 ),
};

const Sint32 pl08_unk_10_01_127[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   344,     -1 ),
};

const Sint32 pl08_unk_10_01_128[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   345,     -1 ),
};

const Sint32 pl08_unk_10_01_129[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   346,     -1 ),
};

const Sint32 pl08_unk_10_01_130[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   347,     -1 ),
};

const Sint32 pl08_unk_10_01_131[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   373,     -1 ),
};

const Sint32 pl08_unk_10_01_132[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   374,     -1 ),
};

const Sint32 pl08_unk_10_01_133[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   375,     -1 ),
};

const Sint32 pl08_unk_10_01_134[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   376,     -1 ),
};

const Sint32 pl08_unk_10_01_135[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   377,     -1 ),
};

const Sint32 pl08_unk_10_01_136[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   378,     -1 ),
};

const Sint32 pl08_unk_10_01_137[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   314,     -1 ),
};

const Sint32 pl08_unk_10_01_138[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   315,     -1 ),
};

const Sint32 pl08_unk_10_01_139[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   316,     -1 ),
};

const Sint32 pl08_unk_10_01_140[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   317,     -1 ),
};

const Sint32 pl08_unk_10_01_141[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   318,     -1 ),
};

const Sint32 pl08_unk_10_01_142[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   319,     -1 ),
};

const Sint32 pl08_unk_10_01_143[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   320,     -1 ),
};

const Sint32 pl08_unk_10_01_144[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   321,     -1 ),
};

const Sint32 pl08_unk_10_01_145[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   322,     -1 ),
};

const Sint32 pl08_unk_10_01_146[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   323,     -1 ),
};

const Sint32 pl08_unk_10_01_147[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   324,     -1 ),
};

const Sint32 pl08_unk_10_01_148[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   325,     -1 ),
};

const Sint32 pl08_unk_10_01_149[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1 ),
};

const Sint32 pl08_unk_10_01_150[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   327,     -1 ),
};

const Sint32 pl08_unk_10_01_151[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   267,     -1 ),
};

const Sint32 pl08_unk_10_01_152[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   268,     -1 ),
};

const Sint32 pl08_unk_10_01_153[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   175,     -1 ),
};

const Sint32 pl08_unk_10_01_154[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   176,     -1 ),
};

const Sint32 pl08_unk_10_01_155[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   177,     -1 ),
};

const Sint32 pl08_unk_10_01_156[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   178,     -1 ),
};

const Sint32 pl08_unk_10_01_157[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   179,     -1 ),
};

const Sint32 pl08_unk_10_01_158[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   180,     -1 ),
};

const Sint32 pl08_unk_10_01_159[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   181,     -1 ),
};

const Sint32 pl08_unk_10_01_160[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   182,     -1 ),
};

const Sint32 pl08_unk_10_01_161[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   183,     -1 ),
};

const Sint32 pl08_unk_10_01_162[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   255,     -1 ),
};

const Sint32 pl08_unk_10_01_163[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   256,     -1 ),
};

const Sint32 pl08_unk_10_01_164[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   289,     -1 ),
};

const Sint32 pl08_unk_10_01_165[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   290,     -1 ),
};

const Sint32 pl08_unk_10_01_166[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   291,     -1 ),
};

const Sint32 pl08_unk_10_01_167[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   292,     -1 ),
};

const Sint32 pl08_unk_10_01_168[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   265,     -1 ),
};

const Sint32 pl08_unk_10_01_169[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   266,     -1 ),
};

const Sint32 pl08_unk_10_01_170[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   261,     -1 ),
};

const Sint32 pl08_unk_10_01_171[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   262,     -1 ),
};

const Sint32 pl08_unk_10_01_172[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   263,     -1 ),
};

const Sint32 pl08_unk_10_01_173[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   264,     -1 ),
};

const Sint32 pl08_unk_10_01_174[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   293,     -1 ),
};

const Sint32 pl08_unk_10_01_175[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   294,     -1 ),
};

const Sint32 pl08_unk_10_01_176[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   251,     -1 ),
};

const Sint32 pl08_unk_10_01_177[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   252,     -1 ),
};

const Sint32 pl08_unk_10_01_178[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   285,     -1 ),
};

const Sint32 pl08_unk_10_01_179[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   286,     -1 ),
};

const Sint32 pl08_unk_10_01_180[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   287,     -1 ),
};

const Sint32 pl08_unk_10_01_181[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   288,     -1 ),
};

const Sint32 pl08_unk_10_01_182[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   253,     -1 ),
};

const Sint32 pl08_unk_10_01_183[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   254,     -1 ),
};

const Sint32 pl08_unk_10_01_184[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   259,     -1 ),
};

const Sint32 pl08_unk_10_01_185[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   260,     -1 ),
};

const Sint32 pl08_unk_10_01_186[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   328,     -1 ),
};

const Sint32 pl08_unk_10_01_187[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   329,     -1 ),
};

const Sint32 pl08_unk_10_01_188[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   330,     -1 ),
};

const Sint32 pl08_unk_10_01_189[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   331,     -1 ),
};

const Sint32 pl08_unk_10_01_190[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   332,     -1 ),
};

const Sint32 pl08_unk_10_01_191[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   333,     -1 ),
};

const Sint32 pl08_unk_10_01_192[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   334,     -1 ),
};

const Sint32 pl08_unk_10_01_193[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   269,     -1 ),
};

const Sint32 pl08_unk_10_01_194[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   270,     -1 ),
};

const Sint32 pl08_unk_10_01_195[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   271,     -1 ),
};

const Sint32 pl08_unk_10_01_196[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   272,     -1 ),
};

const Sint32 pl08_unk_10_01_197[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   273,     -1 ),
};

const Sint32 pl08_unk_10_01_198[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   274,     -1 ),
};

const Sint32 pl08_unk_10_01_199[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   275,     -1 ),
};

const Sint32 pl08_unk_10_01_200[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   276,     -1 ),
};

const Sint32 pl08_unk_10_01_201[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   277,     -1 ),
};

const Sint32 pl08_unk_10_01_202[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl08_unk_10_01_203[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1 ),
};

const Sint32 pl08_unk_10_01_204[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl08_unk_10_01_205[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    78,     -1 ),
};

const Sint32 pl08_unk_10_01_206[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    79,     -1 ),
};

const Sint32 pl08_unk_10_01_207[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    80,     -1 ),
};

const Sint32 pl08_unk_10_01_208[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   257,     -1 ),
};

const Sint32 pl08_unk_10_01_209[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   258,     -1 ),
};

const Sint32 pl08_unk_10_01_210[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    38,     -1 ),
};

const Sint32 pl08_unk_10_01_211[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl08_unk_10_01_212[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    40,     -1 ),
};

const Sint32 pl08_unk_10_01_213[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    41,     -1 ),
};

const Sint32 pl08_unk_10_01_214[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    42,     -1 ),
};

const Sint32 pl08_unk_10_01_215[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   379,     -1 ),
};

const Sint32 pl08_unk_10_01_216[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   380,     -1 ),
};

const Sint32 pl08_unk_10_01_217[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   381,     -1 ),
};

const Sint32 pl08_unk_10_01_218[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   382,     -1 ),
};

const Sint32 pl08_unk_10_01_219[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   383,     -1 ),
};

const Sint32 pl08_unk_10_01_220[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   384,     -1 ),
};

const Sint32 pl08_unk_10_01_221[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   385,     -1 ),
};

const Sint32 pl08_unk_10_01_222[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   386,     -1 ),
};

const Sint32 pl08_unk_10_01_223[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_224[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_225[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_226[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_227[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_228[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_229[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_230[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   394,     -1 ),
};

const Sint32 pl08_unk_10_01_231[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1 ),
};

const Sint32 pl08_unk_10_01_232[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_233[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   412,     -1 ),
};

const Sint32 pl08_unk_10_01_234[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   413,     -1 ),
};

const Sint32 pl08_unk_10_01_235[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_236[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_237[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_238[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_239[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_240[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_241[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   187,     -1 ),
};

const Sint32 pl08_unk_10_01_242[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   189,     -1 ),
};

const Sint32 pl08_unk_10_01_243[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_244[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_245[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_246[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_247[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   385,     -1 ),
};

const Sint32 pl08_unk_10_01_248[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   386,     -1 ),
};

const Sint32 pl08_unk_10_01_249[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   160,     -1 ),
};

const Sint32 pl08_unk_10_01_250[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   161,     -1 ),
};

const Sint32 pl08_unk_10_01_251[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   162,     -1 ),
};

const Sint32 pl08_unk_10_01_252[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   184,     -1 ),
};

const Sint32 pl08_unk_10_01_253[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   185,     -1 ),
};

const Sint32 pl08_unk_10_01_254[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   186,     -1 ),
};

const Sint32 pl08_unk_10_01_255[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   187,     -1 ),
};

const Sint32 pl08_unk_10_01_256[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   188,     -1 ),
};

const Sint32 pl08_unk_10_01_257[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   189,     -1 ),
};

const Sint32 pl08_unk_10_01_258[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   190,     -1 ),
};

const Sint32 pl08_unk_10_01_259[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   196,     -1 ),
};

const Sint32 pl08_unk_10_01_260[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   197,     -1 ),
};

const Sint32 pl08_unk_10_01_261[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_262[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   172,     -1 ),
};

const Sint32 pl08_unk_10_01_263[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   173,     -1 ),
};

const Sint32 pl08_unk_10_01_264[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   174,     -1 ),
};

const Sint32 pl08_unk_10_01_265[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   157,     -1 ),
};

const Sint32 pl08_unk_10_01_266[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   158,     -1 ),
};

const Sint32 pl08_unk_10_01_267[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   159,     -1 ),
};

const Sint32 pl08_unk_10_01_268[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_269[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_270[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_271[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_272[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_273[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   114,     -1 ),
};

const Sint32 pl08_unk_10_01_274[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   115,     -1 ),
};

const Sint32 pl08_unk_10_01_275[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   116,     -1 ),
};

const Sint32 pl08_unk_10_01_276[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   117,     -1 ),
};

const Sint32 pl08_unk_10_01_277[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   118,     -1 ),
};

const Sint32 pl08_unk_10_01_278[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   119,     -1 ),
};

const Sint32 pl08_unk_10_01_279[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   120,     -1 ),
};

const Sint32 pl08_unk_10_01_280[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   121,     -1 ),
};

const Sint32 pl08_unk_10_01_281[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1 ),
};

const Sint32 pl08_unk_10_01_282[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   123,     -1 ),
};

const Sint32 pl08_unk_10_01_283[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   124,     -1 ),
};

const Sint32 pl08_unk_10_01_284[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    90,     -1 ),
};

const Sint32 pl08_unk_10_01_285[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    91,     -1 ),
};

const Sint32 pl08_unk_10_01_286[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    92,     -1 ),
};

const Sint32 pl08_unk_10_01_287[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl08_unk_10_01_288[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl08_unk_10_01_289[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl08_unk_10_01_290[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   200,     -1 ),
};

const Sint32 pl08_unk_10_01_291[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   201,     -1 ),
};

const Sint32 pl08_unk_10_01_292[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   202,     -1 ),
};

const Sint32 pl08_unk_10_01_293[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   191,     -1 ),
};

const Sint32 pl08_unk_10_01_294[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   192,     -1 ),
};

const Sint32 pl08_unk_10_01_295[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   193,     -1 ),
};

const Sint32 pl08_unk_10_01_296[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   194,     -1 ),
};

const Sint32 pl08_unk_10_01_297[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   195,     -1 ),
};

const Sint32 pl08_unk_10_01_298[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_299[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_300[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_301[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_302[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_303[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_304[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_305[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_306[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_307[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_308[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_309[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_310[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_311[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_312[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_313[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_314[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_315[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_316[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_317[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_318[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_319[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_320[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_321[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_322[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   400,     -1 ),
};

const Sint32 pl08_unk_10_01_323[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   401,     -1 ),
};

const Sint32 pl08_unk_10_01_324[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_325[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_326[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   370,     -1 ),
};

const Sint32 pl08_unk_10_01_327[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   371,     -1 ),
};

const Sint32 pl08_unk_10_01_328[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   372,     -1 ),
};

const Sint32 pl08_unk_10_01_329[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   423,     -1 ),
};

const Sint32 pl08_unk_10_01_330[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   424,     -1 ),
};

const Sint32 pl08_unk_10_01_331[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   425,     -1 ),
};

const Sint32 pl08_unk_10_01_332[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   426,     -1 ),
};

const Sint32 pl08_unk_10_01_333[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   427,     -1 ),
};

const Sint32 pl08_unk_10_01_334[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   428,     -1 ),
};

const Sint32 pl08_unk_10_01_335[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   429,     -1 ),
};

const Sint32 pl08_unk_10_01_336[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   430,     -1 ),
};

const Sint32 pl08_unk_10_01_337[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   431,     -1 ),
};

const Sint32 pl08_unk_10_01_338[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   432,     -1 ),
};

const Sint32 pl08_unk_10_01_339[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   433,     -1 ),
};

const Sint32 pl08_unk_10_01_340[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   434,     -1 ),
};

const Sint32 pl08_unk_10_01_341[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   435,     -1 ),
};

const Sint32 pl08_unk_10_01_342[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   436,     -1 ),
};

const Sint32 pl08_unk_10_01_343[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   437,     -1 ),
};

const Sint32 pl08_unk_10_01_344[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   363,     -1 ),
};

const Sint32 pl08_unk_10_01_345[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   364,     -1 ),
};

const Sint32 pl08_unk_10_01_346[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl08_unk_10_01_347[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl08_unk_10_01_348[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   100,     -1 ),
};

const Sint32 pl08_unk_10_01_349[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   101,     -1 ),
};

const Sint32 pl08_unk_10_01_350[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   102,     -1 ),
};

const Sint32 pl08_unk_10_01_351[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   103,     -1 ),
};

const Sint32 pl08_unk_10_01_352[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   104,     -1 ),
};

const Sint32 pl08_unk_10_01_353[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   105,     -1 ),
};

const Sint32 pl08_unk_10_01_354[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   106,     -1 ),
};

const Sint32 pl08_unk_10_01_355[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   107,     -1 ),
};

const Sint32 pl08_unk_10_01_356[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl08_unk_10_01_357[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   109,     -1 ),
};

const Sint32 pl08_unk_10_01_358[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl08_unk_10_01_359[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1 ),
};

const Sint32 pl08_unk_10_01_360[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   112,     -1 ),
};

const Sint32 pl08_unk_10_01_361[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   113,     -1 ),
};

const Sint32 pl08_unk_10_01_362[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   137,     -1 ),
};

const Sint32 pl08_unk_10_01_363[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   138,     -1 ),
};

const Sint32 pl08_unk_10_01_364[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1 ),
};

const Sint32 pl08_unk_10_01_365[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1 ),
};

const Sint32 pl08_unk_10_01_366[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   141,     -1 ),
};

const Sint32 pl08_unk_10_01_367[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   142,     -1 ),
};

const Sint32 pl08_unk_10_01_368[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   143,     -1 ),
};

const Sint32 pl08_unk_10_01_369[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   144,     -1 ),
};

const Sint32 pl08_unk_10_01_370[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   145,     -1 ),
};

const Sint32 pl08_unk_10_01_371[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   146,     -1 ),
};

const Sint32 pl08_unk_10_01_372[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   147,     -1 ),
};

const Sint32 pl08_unk_10_01_373[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   148,     -1 ),
};

const Sint32 pl08_unk_10_01_374[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   149,     -1 ),
};

const Sint32 pl08_unk_10_01_375[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   150,     -1 ),
};

const Sint32 pl08_unk_10_01_376[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   151,     -1 ),
};

const Sint32 pl08_unk_10_01_377[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   152,     -1 ),
};

const Sint32 pl08_unk_10_01_378[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   153,     -1 ),
};

const Sint32 pl08_unk_10_01_379[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   154,     -1 ),
};

const Sint32 pl08_unk_10_01_380[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   155,     -1 ),
};

const Sint32 pl08_unk_10_01_381[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   156,     -1 ),
};

const Sint32 pl08_unk_10_01_382[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   417,     -1 ),
};

const Sint32 pl08_unk_10_01_383[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   418,     -1 ),
};

const Sint32 pl08_unk_10_01_384[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   419,     -1 ),
};

const Sint32 pl08_unk_10_01_385[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   420,     -1 ),
};

const Sint32 pl08_unk_10_01_386[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   405,     -1 ),
};

const Sint32 pl08_unk_10_01_387[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   406,     -1 ),
};

const Sint32 pl08_unk_10_01_388[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   407,     -1 ),
};

const Sint32 pl08_unk_10_01_389[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   408,     -1 ),
};

const Sint32 pl08_unk_10_01_390[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   409,     -1 ),
};

const Sint32 pl08_unk_10_01_391[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   410,     -1 ),
};

const Sint32 pl08_unk_10_01_392[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   411,     -1 ),
};

const Sint32 pl08_unk_10_01_393[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   412,     -1 ),
};

const Sint32 pl08_unk_10_01_394[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   413,     -1 ),
};

const Sint32 pl08_unk_10_01_395[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   438,     -1 ),
};

const Sint32 pl08_unk_10_01_396[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   439,     -1 ),
};

const Sint32 pl08_unk_10_01_397[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   440,     -1 ),
};

const Sint32 pl08_unk_10_01_398[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   441,     -1 ),
};

const Sint32 pl08_unk_10_01_399[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   442,     -1 ),
};

const Sint32 pl08_unk_10_01_400[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   443,     -1 ),
};

const Sint32 pl08_unk_10_01_401[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   444,     -1 ),
};

const Sint32 pl08_unk_10_01_402[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   445,     -1 ),
};

const Sint32 pl08_unk_10_01_403[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   446,     -1 ),
};

const Sint32 pl08_unk_10_01_404[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   447,     -1 ),
};

const Sint32 pl08_unk_10_01_405[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   448,     -1 ),
};

const Sint32 pl08_unk_10_01_406[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   125,     -1 ),
};

const Sint32 pl08_unk_10_01_407[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   126,     -1 ),
};

const Sint32 pl08_unk_10_01_408[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   127,     -1 ),
};

const Sint32 pl08_unk_10_01_409[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   128,     -1 ),
};

const Sint32 pl08_unk_10_01_410[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   129,     -1 ),
};

const Sint32 pl08_unk_10_01_411[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   130,     -1 ),
};

const Sint32 pl08_unk_10_01_412[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   131,     -1 ),
};

const Sint32 pl08_unk_10_01_413[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   132,     -1 ),
};

const Sint32 pl08_unk_10_01_414[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   295,     -1 ),
};

const Sint32 pl08_unk_10_01_415[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   296,     -1 ),
};

const Sint32 pl08_unk_10_01_416[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   297,     -1 ),
};

const Sint32 pl08_unk_10_01_417[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   298,     -1 ),
};

const Sint32 pl08_unk_10_01_418[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   299,     -1 ),
};

const Sint32 pl08_unk_10_01_419[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   300,     -1 ),
};

const Sint32 pl08_unk_10_01_420[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   301,     -1 ),
};

const Sint32 pl08_unk_10_01_421[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   302,     -1 ),
};

const Sint32 pl08_unk_10_01_422[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   303,     -1 ),
};

const Sint32 pl08_unk_10_01_423[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   304,     -1 ),
};

const Sint32 pl08_unk_10_01_424[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   305,     -1 ),
};

const Sint32 pl08_unk_10_01_425[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   306,     -1 ),
};

const Sint32 pl08_unk_10_01_426[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   307,     -1 ),
};

const Sint32 pl08_unk_10_01_427[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   203,     -1 ),
};

const Sint32 pl08_unk_10_01_428[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   204,     -1 ),
};

const Sint32 pl08_unk_10_01_429[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   205,     -1 ),
};

const Sint32 pl08_unk_10_01_430[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   206,     -1 ),
};

const Sint32 pl08_unk_10_01_431[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   207,     -1 ),
};

const Sint32 pl08_unk_10_01_432[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   163,     -1 ),
};

const Sint32 pl08_unk_10_01_433[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   164,     -1 ),
};

const Sint32 pl08_unk_10_01_434[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   165,     -1 ),
};

const Sint32 pl08_unk_10_01_435[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   166,     -1 ),
};

const Sint32 pl08_unk_10_01_436[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   167,     -1 ),
};

const Sint32 pl08_unk_10_01_437[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   168,     -1 ),
};

const Sint32 pl08_unk_10_01_438[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   169,     -1 ),
};

const Sint32 pl08_unk_10_01_439[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   170,     -1 ),
};

const Sint32 pl08_unk_10_01_440[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   171,     -1 ),
};

const Sint32 pl08_unk_10_01_441[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   216,     -1 ),
};

const Sint32 pl08_unk_10_01_442[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   217,     -1 ),
};

const Sint32 pl08_unk_10_01_443[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   218,     -1 ),
};

const Sint32 pl08_unk_10_01_444[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   219,     -1 ),
};

const Sint32 pl08_unk_10_01_445[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   220,     -1 ),
};

const Sint32 pl08_unk_10_01_446[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   221,     -1 ),
};

const Sint32 pl08_unk_10_01_447[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   222,     -1 ),
};

const Sint32 pl08_unk_10_01_448[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   223,     -1 ),
};

const Sint32 pl08_unk_10_01_449[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   224,     -1 ),
};

const Sint32 pl08_unk_10_01_450[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   225,     -1 ),
};

const Sint32 pl08_unk_10_01_451[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   208,     -1 ),
};

const Sint32 pl08_unk_10_01_452[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   209,     -1 ),
};

const Sint32 pl08_unk_10_01_453[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1 ),
};

const Sint32 pl08_unk_10_01_454[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   211,     -1 ),
};

const Sint32 pl08_unk_10_01_455[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   212,     -1 ),
};

const Sint32 pl08_unk_10_01_456[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   213,     -1 ),
};

const Sint32 pl08_unk_10_01_457[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   214,     -1 ),
};

const Sint32 pl08_unk_10_01_458[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   215,     -1 ),
};

const Sint32 pl08_unk_10_01_459[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   196,     -1 ),
};

const Sint32 pl08_unk_10_01_460[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   197,     -1 ),
};

const Sint32 pl08_unk_10_01_461[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   157,     -1 ),
};

const Sint32 pl08_unk_10_01_462[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   158,     -1 ),
};

const Sint32 pl08_unk_10_01_463[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   159,     -1 ),
};

const Sint32 pl08_unk_10_01_464[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   226,     -1 ),
};

const Sint32 pl08_unk_10_01_465[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   227,     -1 ),
};

const Sint32 pl08_unk_10_01_466[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   228,     -1 ),
};

const Sint32 pl08_unk_10_01_467[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   229,     -1 ),
};

const Sint32 pl08_unk_10_01_468[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   230,     -1 ),
};

const Sint32 pl08_unk_10_01_469[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   231,     -1 ),
};

const Sint32 pl08_unk_10_01_470[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   232,     -1 ),
};

const Sint32 pl08_unk_10_01_471[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   233,     -1 ),
};

const Sint32 pl08_unk_10_01_472[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   234,     -1 ),
};

const Sint32 pl08_unk_10_01_473[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   449,     -1 ),
};

const Sint32 pl08_unk_10_01_474[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   450,     -1 ),
};

const Sint32 pl08_unk_10_01_475[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_476[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl08_unk_10_01_477[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   243,     -1 ),
};

const Sint32 pl08_unk_10_01_478[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   244,     -1 ),
};

const Sint32 pl08_unk_10_01_479[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   245,     -1 ),
};

const Sint32 pl08_unk_10_01_480[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   246,     -1 ),
};

const Sint32 pl08_unk_10_01_481[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   247,     -1 ),
};

const Sint32 pl08_unk_10_01_482[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   248,     -1 ),
};

const Sint32 pl08_unk_10_01_483[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   249,     -1 ),
};

const Sint32 pl08_unk_10_01_484[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   250,     -1 ),
};

const Sint32 pl08_unk_10_01_485[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

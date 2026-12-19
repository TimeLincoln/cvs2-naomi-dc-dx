/* The fighters' shots and effects, each set by its character's modules, and the shared sparks,
   dust and screen effects they use. */
#ifndef EFFECT_H
#define EFFECT_H

#include "pl_work.h"

/* the fighters' shots and effects */
extern PLAYER_WORK *pshl00_set( PLAYER_WORK *w, Uint8 type ) ;	/* Ryu's Hadouken: 0, 1 Shakunetsu, 2 to 4 Shinkuu */
extern void pls00_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Ryu's: 0 the whirl under his air Shinkuu Tatsumaki */
extern void shl00_ef_init( PLAYER_WORK *w ) ;	/* Ryu's effects set up (nothing calls it) */
extern void efct01_set( PLAYER_WORK *w ) ;	/* Ken's effects set up */
extern void pls01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Shoryuken's flame */
extern PLAYER_WORK *pshl01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Hadouken */
extern PLAYER_WORK *efct02_set( PLAYER_WORK *w ) ;	/* Chun-Li's effects set up, the work */
extern PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chun-Li's: 0 the thing of one of her entrances; its work */
extern PLAYER_WORK *pshl02_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* her Kikouken: 0, 1 Kikoushou */
extern PLAYER_WORK *efct03_set( PLAYER_WORK *w ) ;	/* Guile's effects set up, the work */
extern PLAYER_WORK *pshl03_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Sonic Boom: 0, 1 the Sonic Hurricane, 2 the entrance's */
extern void ef_phit_spe_ctr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* another effect at a place by the fighter */
extern void ef_phit_spe_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and another */
extern void ef_phit_blade_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a burst and its pieces at a place by the fighter's opponent */
extern void ef_phit_sup_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and a fourth */
extern void ef_gcancel_set( PLAYER_WORK *w ) ;	/* a hit's mark where it met (hit_mark_x, hit_mark_y) */
extern PLAYER_WORK *efct04_set( PLAYER_WORK *w ) ;	/* Zangief's effects set up, the work */
extern void pls04_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Zangief's: 0 the whirl under his Double Lariat */
extern PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Yoga Fire, 1 the Flame, 2 the Blast */
extern PLAYER_WORK *pls05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Dhalsim's: 0 the picture of his entrance; its work */
extern PLAYER_WORK *efct06_set( PLAYER_WORK *w ) ;	/* E. Honda's effects set up, the work */
extern PLAYER_WORK *pls06_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of E. Honda's: 0 the picture of his stamp; its work */
extern PLAYER_WORK *pshl06_set( PLAYER_WORK *w ) ;	/* the Oni-Musou's effect */
extern PLAYER_WORK *efct07_set( PLAYER_WORK *w ) ;	/* Blanka's effects set up, the work */
extern void pls07_set( PLAYER_WORK *w, Uint8 type ) ;	/* the Ground Shave's sparks, by its step */
extern PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind ) ;	/* a piece of Vega's (nothing sets one) */
extern PLAYER_WORK *efct08_nail_set( PLAYER_WORK *w ) ;	/* Vega's claw set up, the work */
extern PLAYER_WORK *efct09_set( PLAYER_WORK *w ) ;	/* Sagat's */
extern PLAYER_WORK *pshl09_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Tiger Shot: 0, 1 the Ground Tiger Shot, 2 to 7 the Tiger Cannon's */
extern PLAYER_WORK *efct08_mask_set( PLAYER_WORK *w ) ;	/* his mask, which a hit can knock off, the work */
extern PLAYER_WORK *efct08_set( PLAYER_WORK *w ) ;	/* the effect of his second win pose, the work */
extern PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Vega's: 0 the thing he tosses, 1 the thing that drops as he comes in; its work */
extern PLAYER_WORK *efct0a_set( PLAYER_WORK *w ) ;	/* M. Bison's effects set up */
extern PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* an effect of M. Bison's: 0 his glow, 1 the cape of his entrance, 2 his warp's shadows (type0 1 the other way); its work */
extern PLAYER_WORK *pshl0a_set( PLAYER_WORK *w ) ;	/* his Psycho Shot, by the button's strength */
extern void efct0f_set( PLAYER_WORK *w ) ;	/* Evil Ryu's effects set up */
extern void efct22_set( PLAYER_WORK *w ) ;	/* Joe Higashi's effects set up */
extern PLAYER_WORK *pls22_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Joe's */
extern PLAYER_WORK *pls22_cyc_set( PLAYER_WORK *w, Uint8 no ) ;	/* another effect of his level 3 super combo */
extern PLAYER_WORK *pls22_set2( PLAYER_WORK *sw, Uint8 type ) ;	/* an effect on one of his tornados, which it follows */
extern PLAYER_WORK *pshl22_set( PLAYER_WORK *w, Uint8 type ) ;	/* his tornados: 0 the Hurricane Upper's, 1 to 6 the Screw Upper's, by its level */
extern PLAYER_WORK *pshl15_set( PLAYER_WORK *w ) ;	/* Kim's Haki Kyaku: the floor's crack */
extern PLAYER_WORK *efct0b_set( PLAYER_WORK *w ) ;	/* Sakura's effects set up */
extern PLAYER_WORK *efct0b_set2( PLAYER_WORK *w ) ;	/* the effect of her third win pose */
extern PLAYER_WORK *pshl0b_set( PLAYER_WORK *w, Uint8 type ) ;	/* her Hadouken: 0 held, 1 to 3 the Shinkuu's, 4 the plain one */
extern PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, Uint8 type ) ;	/* Cammy's entrance effect */
extern PLAYER_WORK *efct0d_set( PLAYER_WORK *w ) ;	/* Akuma's effects set up */
extern void pls0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Akuma's: 0 the mark on his frames, 1 and 2 the pictures that fade out and in beside him, 3 one that follows his frames, 4 the mark at the screen's middle; 5 on the Dreamcast, a solid one beside him */
extern PLAYER_WORK *pshl0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Gou Hadouken, 1 the Zankuu, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern void pls0f_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Evil Ryu's: 0 the mark at the screen's middle */
extern PLAYER_WORK *pshl0f_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Hadouken, 1 the Shakunetsu, 2 to 4 the Shinkuu Hadouken, 5 the level 3 one */
extern PLAYER_WORK *efct10_set( PLAYER_WORK *w ) ;	/* Kyo's effects set up */
extern void pls10_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Kyo's, his flames */
extern void exp10_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* his flames, at a place by him */
extern PLAYER_WORK *pshl10_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Orochinagi's flame */
extern void efct11_set( PLAYER_WORK *w ) ;	/* Iori's effects set up */
extern void pls11_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Iori's */
extern PLAYER_WORK *pshl11_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Yami Barai, 1 the Saika's flame */
extern void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* a fire of Iori's at a place by him */
extern void yami_kasu11_set( PLAYER_WORK *sw ) ;	/* a flame where his shot sw is */
extern PLAYER_WORK *efct12_set( PLAYER_WORK *w ) ;	/* Terry's effects set up */
extern void pls12_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Terry's */
extern PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 to 2 the Power Geyser's blasts, 6 to 8 the Power Wave */
extern PLAYER_WORK *efct13_set( PLAYER_WORK *w ) ;	/* Ryo's effects set up */
extern PLAYER_WORK *pshl13_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Ko-Ou Ken, 1 it in the air, 2 the Haoh Shoukou Ken */
extern PLAYER_WORK *efct14_set( PLAYER_WORK *w ) ;	/* Mai's effects set up */
extern void shl20_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* her flames through the Hishou Ryuu En Jin, set by nothing */
extern PLAYER_WORK *free14_ps_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *pshl14_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Ka Chou Sen, 1 and 5 the Ryuu En Bu's flame, 2, 3 and 6 the Kagerou no Mai's */
extern PLAYER_WORK *pl0e_bat_set( PLAYER_WORK *w, Uint8 no ) ;	/* Morrigan's bats: 0 to 3 in the fight, 4 to 7 in her entrance and win poses; the work */
extern PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, PLAYER_WORK *pw, Uint8 type ) ;	/* the bats as she leaves the Darkness Illusion */
extern PLAYER_WORK *efct0e_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;	/* her other effects: 0 to 3 following her dash, 4 the bits off her, 5 a picture stepped by her buttons, 6 the Vector Drain's, 7 one at a place by its type, 8 one held to her opponent; the work */
extern PLAYER_WORK *pshl0e_00_set( PLAYER_WORK *w ) ;	/* her Soul Fist */
extern PLAYER_WORK *pshl0e_es_set( PLAYER_WORK *w ) ;	/* the Finishing Shower's shots */
extern PLAYER_WORK *pshl0e_01_set( PLAYER_WORK *w ) ;	/* the Soul Fist in the air */
extern PLAYER_WORK *pshl0e_esj_set( PLAYER_WORK *w ) ;	/* the Finishing Shower in the air */
extern void darkness_set( PLAYER_WORK *w ) ;	/* the Darkness Illusion's screen, once it catches */
extern PLAYER_WORK *efct23_set( PLAYER_WORK *w ) ;	/* Eagle's effects set up */
extern PLAYER_WORK *efct23_smoke_set( PLAYER_WORK *w ) ;	/* the flash of his counter super combo's swings */
extern PLAYER_WORK *pshl23_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot he knocks back */
extern void efct24_set( PLAYER_WORK *w ) ;	/* Maki's effects set up */
/* shl36_ef.c defines it with type a Uint8; pl24.c was built against a prototype with type an int
   (pl24_sp69's zero stores show it) */
#ifdef SHL36_EF_SET_NEW
extern PLAYER_WORK *pls24_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of hers */
#else
extern void pls24_set( PLAYER_WORK *w, int type ) ;
#endif
extern void efct25_set( PLAYER_WORK *w ) ;	/* Kyosuke's effects set up */
extern PLAYER_WORK *pls25_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Kyosuke's */
extern PLAYER_WORK *pshl25_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his cutters and the level 3's blows */
extern void efct26_set( PLAYER_WORK *w ) ;	/* Athena's effects set up */
extern PLAYER_WORK *pls26_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Athena's */
extern PLAYER_WORK *pshl26_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Psycho Ball, 1 the reflector, 2 and 3 the super combo's balls, 4 their shot */
extern PLAYER_WORK *pls27_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chang's */
extern PLAYER_WORK *pshl27_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 his iron ball, kept at shot_w from the start, 1 the punches pressed fast's */
extern void efct28_set( PLAYER_WORK *w ) ;	/* Todoh's effects set up */
extern PLAYER_WORK *pls28_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Todoh's */
extern PLAYER_WORK *pshl28_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his waves: 0 the Kuuga, 1 upward, 2 in the air, 3 the super combo's; each in pieces by no */
extern void efct29_set( PLAYER_WORK *w ) ;	/* Rock's effects set up */
extern void pls29_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rock's */
extern void ef_delshl29_set( PLAYER_WORK *sw ) ;	/* his effect at his shot sw's place */
extern PLAYER_WORK *pshl29_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 and 1 the Reppuken, 3 the Shine Knuckle's; the last set is his shot_w */
extern void pl29_crack_set( PLAYER_WORK *w ) ;	/* Rock's Crack Counter: an attack caught, the kick up starts */
extern void efct2a_set( PLAYER_WORK *w ) ;	/* Hibiki's effects set up */
extern PLAYER_WORK *pls2a_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Hibiki's */
extern void efct2b_set( PLAYER_WORK *w ) ;	/* Haohmaru's effects set up */
extern void pls2b_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Haohmaru's */
extern PLAYER_WORK *pshl2b_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the tornado; the last set is his shot_w */
extern void efct2c_set( PLAYER_WORK *w ) ;	/* Yun's effects set up */
extern void pls2c_set( PLAYER_WORK *w, Sint8 type, Sint8 type0 ) ;	/* an effect of Yun's */
extern PLAYER_WORK *pshl2c_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the kick super's, 1 the level 3 dive's throw, 2 the stamping palm's */
extern PLAYER_WORK *efct2d_set( PLAYER_WORK *w ) ;	/* Shin Gouki's effects set up */
extern void pls2d_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Shin Gouki's */
extern PLAYER_WORK *pshl2d_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 1 the Zankuu Hadouken, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern PLAYER_WORK *efct2e_set( PLAYER_WORK *w ) ;	/* God Rugal's effects set up */
extern void pls2e_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of God Rugal's */
extern PLAYER_WORK *pshl2e_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots, by the move */
extern PLAYER_WORK *efct2f_set( PLAYER_WORK *w ) ;	/* Rolento's effects set up */
extern PLAYER_WORK *pl2f_wire_efct( PLAYER_WORK *w, Uint8 end ) ;	/* the dust of his dash, every eighth frame or at its end */
extern PLAYER_WORK *pls2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rolento's */
extern void Rolent_fire_pull( PLAYER_WORK *w ) ;	/* four puffs about a fighter */
extern PLAYER_WORK *pshl2f_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his grenades and shots */
extern void pshl2f1_exp0_pull( PLAYER_WORK *w ) ;	/* a blow's spark 16 up from a work of his, and its sound */
extern void pshl2f1_exp1_pull( PLAYER_WORK *w ) ;	/* the same at a place picked at random */
extern void pl23_golf_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his swing */
extern void pl23_gatck_set( PLAYER_WORK *w ) ;	/* an attack caught by his counter super combo */
extern void pl16_atemi_set( PLAYER_WORK *w ) ;	/* Geese's counter: an attack caught, the throw starts */
extern void efct16_set( PLAYER_WORK *w ) ;	/* Geese Howard's effects set up */
extern void pls16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Geese's */
extern PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Shippuken, 1 and 2 the Reppuken, 3 the Raging Storm's and the three shots */
extern void pl17_sado_set( PLAYER_WORK *w ) ;	/* Yamazaki's counter: an attack caught, the blow back starts */
extern void pl17_kaesi_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his Baigaeshi, and lost */
extern void efct17_set( PLAYER_WORK *w ) ;	/* Ryuji Yamazaki's effects set up */
extern void pls17_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Yamazaki's */
extern PLAYER_WORK *pshl17_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* the shot the Baigaeshi sends back, by its strength */
extern PLAYER_WORK *efct18_set( PLAYER_WORK *w ) ;	/* Raiden's effects set up */
extern void shl24_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* a flash of his, set by nothing */
extern PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his mist: 0 the Dokugiri's, 1 the super combo's */
extern PLAYER_WORK *efct19_set( PLAYER_WORK *w ) ;	/* Rugal's effects set up */
extern void pls19_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Rugal's: 0 to 3 his entrances', 4 to 6 his special move 8's */
extern PLAYER_WORK *pshl19_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
extern PLAYER_WORK *efct1a_set( PLAYER_WORK *w ) ;	/* Vice's effects set up */
extern void pls1a_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Vice's: 0 to 3 and 5 to 8 her grabs' and slams', 43 on a picture of her frames' */
extern void efct1b_set( PLAYER_WORK *w ) ;	/* Benimaru's effects set up */
extern void shl27_third_ef_init( PLAYER_WORK *w ) ;	/* the third loose part of shl27_init alone, set up */
extern void pls1b_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Benimaru's */
extern PLAYER_WORK *pshl1b_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
extern void efct1c_set( PLAYER_WORK *w ) ;	/* Yuri's effects set up */
extern PLAYER_WORK *pshl1c_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* her shots, by the move */
extern void efct1d_set( PLAYER_WORK *w ) ;	/* King's effects set up */
extern void pls1d_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers */
extern PLAYER_WORK *pshl1d_set( PLAYER_WORK *w, Uint8 type ) ;	/* her kicked shots, by the move */
extern void efct1e_set( PLAYER_WORK *w ) ;	/* Nakoruru's effects set up */
extern PLAYER_WORK *pls1e_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers, its work */
extern void pet1e_set( PLAYER_WORK *w ) ;	/* Mamahaha, her hawk, set up to follow her */
extern PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no ) ;	/* a shot of Mamahaha's, its work */
extern PLAYER_WORK *pshl1e_set2( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;	/* her shots, by the move */
extern void pl1e_rate_sub( PLAYER_WORK *w, int spd ) ;	/* a move along its dir */
extern int pl1e_get_dir( XYZ *from, XYZ *to ) ;	/* the direction, 0 to 31, from one place to another */
extern void efct1f_set( PLAYER_WORK *w ) ;	/* Orochi Iori's effects set up */
extern void pls1f_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of his */
extern PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, Sint8 type, Sint8 no ) ;	/* an effect of Balrog's */
extern PLAYER_WORK *pshl20_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots: 0 the Gigaton Blow's */
extern PLAYER_WORK *pshl21_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Gadouken: 0, 1 to 3 the Shinkuu Gadouken's by its level */
extern PLAYER_WORK *pshl04_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* the Banishing Flat's effect */
extern void cam_shake_set( Uint8 type ) ;	/* the screen shaken */
extern void gouki_mp_on( void ) ;	/* both fighters hidden, the screen dark */
extern void gouki_mp_off( PLAYER_WORK *em ) ;	/* both shown again */
extern void hibiki_mp_on0( void ) ;	/* the same as gouki_mp_on */
extern void hibiki_mp_on1( void ) ;	/* the screen white behind both fighters, for a throw's flash */
extern void hibiki_mp_off( PLAYER_WORK *em ) ;	/* both shown again and the back's colour back */
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */
extern void s3l_fade_in_set( Uint16 time ) ;	/* the song faded back in */
extern void ef_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a heavy landing's dust, with a shake */
extern void ef_sp_gr_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone is slammed down */
extern void ef_sp_wall_hit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone hits the screen's side, with a shake */
extern void ef_bomb_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter, with the pad's shake */
extern void ef_phit_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a small hit's sparks at x and y from the fighter */
extern void ef_hit_set( PLAYER_WORK *w ) ;	/* the sparks where the attack hit, by its kind, and the pieces */
extern void ef_pgcancel_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a counter catches an attack */
extern void ef_guard_set( PLAYER_WORK *w ) ;	/* a guarded hit's sparks at its place (hit_mark_x, hit_mark_y) */
extern void ef_spark1_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a spark, of kind 3, at x and y from the fighter */
extern void ef_pguard_sp_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two sparks, of kinds 3 and 5, at x and y from the fighter */
extern void ef_gcrush_set( PLAYER_WORK *w ) ;	/* the other guard's burst at the hit's place, with sound 68 */

#endif

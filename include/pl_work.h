/* PLAYER_WORK, the work the work lists run: what CvS2's code is known to use of it,
   and the pool and lists it comes from. */
#ifndef PL_WORK_H
#define PL_WORK_H

#include "types.h"
#include "nl.h"
#include "fighter.h"
#include "system.h"	/* CVS2_REV2 */

/* a command being read from the stick and buttons */
typedef struct COM_WORK {
	Sint8	pl_check_no ;		/* 000: the step reached, an index of the reader's jump table */
	Sint8	pl_check_ptr ;		/* 001: the command's word read next; a turn's way reached */
	Sint8	pl_check_dir ;		/* 002: a turn's way, 1 or -1; a mash's count of the second buttons */
	Sint8	pl_check_timer ;		/* 003: the frames left for the next step */
	Sint8	pl_sw_flag ;	/* 004: set by a move just before it reads the command: the stick is read by the facing (pl_sw_buff), not by the opponent's side (pl_sp_buff); a mash's count of the heavy buttons */
	Uint8	pl_check_ok ;	/* 005: 2 when the command is done, then counted down */
	Sint16	pl_check_cnt ;		/* 006: the buttons that finished it; a turn's quarters left, a hold's frames */
} COM_WORK ;

/* a 16.16 number, a fighter's place or speed, also read by its whole part */
typedef union {
	Sint32	l ;
	struct { Uint16 l ; Sint16 h ; } w ;
} FIXED ;

/* a place or a speed in 16.16: x, y (up) and z */
typedef struct {
	FIXED	x, y, z ;
} XYZ ;

/* a jump's speeds and their changes each frame, the work's rate_x to rate_gy for one way */
typedef struct JUMP_SPD {
	Sint32	rate_x, rate_y, rate_gx, rate_gy ;
} JUMP_SPD ;

/* a fighter's jumps: straight up, forward and back */
typedef struct JUMP_SPD_TBL {
	JUMP_SPD	way[3] ;
} JUMP_SPD_TBL ;

/* a box of a fighter's: its place from the fighter's, and its half width and height. The push boxes,
   the body boxes and each attack's box are all laid out so. */
typedef struct HIT_BOX {
	Sint16	atari_dx, atari_dy, atari_lx, atari_ly ;
} HIT_BOX ;

/* a frame's boxes, eight bytes in pat_tbl_top: its body boxes in head_tbl_ptr, body_tbl_ptr and foot_tbl_ptr,
   its push box in oshi_tbl_ptr and the box it is caught by; 0 none */
typedef struct FRAME_BOX {
	Uint8	head ;	/* 000 */
	Uint8	body ;	/* 001 */
	Uint8	foot ;	/* 002 */
	Uint8	oshi ;	/* 003 */
	Uint8	catch ;	/* 004 */
	Uint8	dummy1, dummy2, dummy3 ;	/* 005: spare */
} FRAME_BOX ;

/* a frame's first word: its timer and flags, or after a frame with FRAME_LOOP, where the
   animation goes on, from the start of the fighter's data (table_bin's bin_tbl) */
typedef union FRAME_HEAD {
	struct {
		Sint8	chr_cnt ;	/* 000: its frames (the work's cg_ctr) */
		Sint8	seq_type ;	/* 001: FRAME_END, FRAME_LOOP (the work's cg_end_flag) */
		Sint8	chr_type0 ;	/* 002: copied to the work's cg_prm */
		Sint8	chr_type1 ;	/* 003: and cg_type */
	} b ;
	Sint32	loop_ofs ;
} FRAME_HEAD ;
#define FRAME_END	0x40	/* the last frame: the animation stops on it */
#define FRAME_LOOP	0x80	/* the next frame is the loop's offset */

/* a frame of a fighter's animation */
typedef struct FRAME_DATA {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	pno ;		/* 004: the picture, the work's spr_no */
	Sint16	snd_req ;	/* 006: a sound at this frame (pl_chr_tbl_sd), -1 none */
	Uint8	hit_no ;	/* 008: the body boxes, in the fighter's pat_tbl_top; set while its attack is out */
	Uint8	atck_no ;	/* 009: the attack, in the fighter's hit_data_tbl */
	Uint8	zip_no ;	/* 00a: the fighter's frame_act, in its frame_act_tbl */
	Sint8	land_high ;	/* 00b: the height of its feet over its y, for the landing checks; character 27's loose part's picture (shl27_init.c) */
	Uint8	pl_free ;	/* 00c: a number for the character's own code at this frame, 0 for none: Eagle's voice, its part's picture or place, Morrigan's bats' mode (shl14_bat.c) */
	Sint8	guard ;		/* 00d: how the frame guards; -1 for no body */
	Uint8	fm_no ;	/* 00e: copied to the work's fm_no; nothing here reads it */
	Uint8	catch_se ;	/* 00f: the shared sound of the one held, 1 to 8 (Yun's throw, pshl2c.c); 0 none */
	Uint8	catch_no ;	/* 010: where a throw holds the one it throws, its CATCH_POS */
	Uint8	ef_pos_no ;	/* 011: its places for the effects round the fighter, in PL_DATA_HEAD's ef_pos_tbl */
	Uint8	free_no ;	/* 012: the animation of the fighter's part drawn just behind him, in his effects' table, 0 for none (free_char_set); Morrigan's, her bats' pose */
	Uint8	efct_no ;	/* 013: and of the one just in front; some characters' a step of their own */
} FRAME_DATA ;

/* four bytes a fighter's frame picks (its zip_no), the fighter's frame_act */
typedef struct FRAME_ACT {
	Sint8	unk_00 ;
	Sint8	hs_cancel ;	/* 001: 1 and 2 let hs_char_move and hs_char_move2 move the animation */
	Sint8	unk_02 ;
	Sint8	yoke_no ;	/* 003: the frame's dodge, in the computer's dodge tables; below 0 none */
} FRAME_ACT ;

/* a frame of an effect's short animation */
typedef struct EF_FRAME {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	pno ;		/* 004: the picture */
	Sint16	snd_req ;	/* 006: a sound at this frame, -1 none */
} EF_FRAME ;

/* a fighter's stick and buttons, one way of reading them (pl_lever_set) */
typedef struct PL_SW {
	Uint16	new ;		/* held this frame */
	Uint16	old ;		/* held the frame before */
	Uint16	on ;		/* newly pressed */
	Uint16	on1 ;		/* newly pressed the frame before */
	Uint16	off ;		/* let go */
	Uint16	trg ;		/* changed */
} PL_SW ;

/* an entry of a ranking: a game's team, its name and its score */
typedef struct RANK_DATA {
	Sint8	pl_type[4] ;	/* 000: the team's characters, 48 after the last */
	Sint8	rankin ;	/* 004: set on the entry just made */
	Sint8	groove ;	/* 005 */
	Sint8	wins ;	/* 006: the fighter's win_cnt, its wins in versus */
	Sint8	ending ;	/* 007: the ending reached, ( Sys->ending_type - 1 ) / 2 + 1 (0 none), and 0x80 when no other side joined; shown as a mark */
	Sint8	name[4] ;	/* 008: the name entered, as letter numbers */
	Sint32	score ;		/* 00c */
	Sint32	play_time ;	/* 010: Sys->game_play_time, survival's time, which orders its ranking after the wins */
	Sint32	default_flag ;	/* 014: 1 the entry was made with settings changed from their defaults (ex_option_ck) */
#ifdef TARGET_DC
	Sint16	sv_wins ;	/* 018: the fighter's surv_win_cnt, its wins in survival */
	Uint8	unk_1a[0x20 - 0x1a] ;
#endif
} RANK_DATA ;

typedef struct PLAYER_WORK {
	Sint8	be_flag ;	/* 000: 1 while it is in the fight */
	Sint8	pl_type ;	/* 001: a fighter's character, 0 Ryu to 47 */
	Uint8	in_screen ;	/* 002: whether it is drawn: 1 drawn, 0 hidden */
	Uint8	chain_no ;	/* 003: the list it is in */
	Sint8	routine_0 ;	/* 004: the steps, each within the one before (signed) */
	Sint8	routine_1 ;	/* 005 */
	Sint8	routine_2 ;	/* 006 */
	Sint8	routine_3 ;	/* 007 */
	struct PLAYER_WORK *work_prev ;	/* 008: the work before it in its list, or the next free one */
	struct PLAYER_WORK *work_next ;	/* 00c: the work after it in its list */
	void	( *jmp_addr )( struct PLAYER_WORK *w ) ;	/* 010: the routine its list runs each frame */
	struct PLAYER_WORK *ef_w ;	/* 014: the effect work it keeps hold of: not 0 while a shot of its own is out; in survival's screens, the fighter shown */
	struct PLAYER_WORK *master_add ;	/* 018: an effect's: the fighter or work that made it */
	Sint16	timer0 ;	/* 01c */
	Sint16	timer1 ;	/* 01e */
	Sint8	type ;	/* 020: a work's kind, each module's own: an effect's setter's type; in the opening, the routine jmp_addr runs */
	Uint8	type0 ;	/* 021: beside type: an effect's number in its set; in the opening, its keys */
	Sint8	dir ;	/* 022: a direction, the one dir_move moves it in, 0 to 31; in the opening, its model */
	Sint8	id ;	/* 023: a work's own number; in the opening, its turn */
	Sint8	obj_prio ;	/* 024: the priority its sprite is drawn at (prio_z) */
	Sint8	pl_color ;	/* 025: a fighter's colour; from 8 on, its first line is the system's */
	Sint8	src_mode ;	/* 026: with OBJ_TRNSL_MODE, how the model is blended (nlSetTrnslMode's src) */
	Sint8	dst_mode ;	/* 027: and dst */
	Sint32	draw_type ;	/* 028: how the work is drawn (OBJ_POS ...) */
	void	*obj ;		/* 02c: the model drawn */
	VEC3	pos ;		/* 030 */
	XYZ	xyz ;		/* 03c: a fighter's place: x, y (up) and z */
	VEC3	scale ;		/* 048 */
	VEC3	spd ;	/* 054: its step each frame, added to pos or scale (dm09_pos_add); for some works the place it moves to, or in the opening a move added to acc */
	NLCOLOR	col ;		/* 060: its colour: a, how solid it is drawn, 0 to 1, and r, g and b; copied whole */
	VEC3	acc ;	/* 070: the step's change each frame; for some works the place it moves to, or in the opening the place spd is added to */
	VEC3	rot ;		/* 07c: the turns about x, y and z */
	Sint16	obj_no ;	/* 088: its model's number in the scene's or the effects' (scene_head->obj[obj_no]) */
	Sint8	cam_no ;	/* 08a: the camera it is drawn with */
	Sint8	prio_level ;	/* 08b: its order in its priority's draw list, the highest first */
	Sint8	pl_no ;	/* 08c: an effect's side, whose CHAR_DATA its sprites and sounds come from (its setter's pl_id) */
	Uint8	unk_8d ;
	Uint8	square_flag ;	/* 08e: 1 its pictures are drawn at their own width, not twice it (a fighter's from pl_spr_x1_tbl, its effects' copied or set); the combo mark's hits shown (bonus.c) */
	Uint8	utimer ;	/* 08f: a count of the work's own: a shot's frames to its next hit, a fade's, a page, a combo's hits */
	Sint32	rate_x ;	/* 090: its speed in x, 16.16 a frame; in the opening, its path */
	Sint32	rate_y ;	/* 094: in y; in the opening, its fade */
	Sint32	rate_gx ;	/* 098: the speed's change each frame, in x */
	Sint32	rate_gy ;	/* 09c: and in y */
	struct PL_ADRS *table_bin ;	/* 0a0: a fighter's data, part by part */
	Sint8	chr_dir ;	/* 0a4: the way it faces: 0 left, 1 right (toward a higher x) */
	Sint8	color_flag ;	/* 0a5: set with obj_color; nothing here reads it */
	Sint16	obj_color ;	/* 0a6: a fighter's first palette line */
	Uint8	range_u ;	/* 0a8: its reach up from xyz, for the screen checks (screen_in_ck) */
	Uint8	range_d ;	/* 0a9: down */
	Uint8	range_l ;	/* 0aa: right, whichever way it faces, held against the screen's left edge */
	Uint8	range_r ;	/* 0ab: left, held against its right edge */
	Sint32	disp_ang ;	/* 0ac: the angle its sprite is drawn at, 16 bits */
	Uint8	unk_b0[0xb1 - 0xb0] ;
	Sint8	master_id ;	/* 0b1: the side the work belongs to: a fighter's pl_id, kept by its shots; a shot sent back takes the other's */
	Sint8	cg_type ;	/* 0b2: the code its frame passes to the program (CHR01) */
	Sint8	cg_prm ;	/* 0b3: a number its frame passes beside it: a step, a place, a picture (CHR00) */
	Sint8	cg_ctr ;	/* 0b4: the frames left in the frame */
	Sint8	cg_end_flag ;	/* 0b5: the frame's flags; -1 once the animation has ended */
	Sint16	spr_no ;	/* 0b6: the character data's picture drawn, -1 none */
	Uint8	fm_no ;	/* 0b8: the frame's fm_no, copied as the frame starts (char_set3); never read */
	Uint8	unk_b9[0xbc - 0xb9] ;
	struct FRAME_DATA *code_ptr ;	/* 0bc: the animation's current frame */
	MATRIX	*base_mtx ;	/* 0c0: a matrix the model's is made from */
	MATRIX	obj_mtx ;	/* 0c4: the model's matrix, made each frame */
	Float	scroll_u ;	/* 104: its model's texture scroll, added to each u as it is drawn (obj_uv_scroll) */
	Float	scroll_v ;	/* 108: and taken from each v */
	Uint8	unk_10c[0x114 - 0x10c] ;
	Uint8	comn_free[0x30] ;	/* 114: a work's own bytes; a fighter's [1] read by Mai's unused flames (shl20_ef), [2] by character 26's effect (shl26_ef) */
	/* a fighter's from here; a work of the pool has only the head */
	Uint8	muteki_flag ;	/* 144: set by a move while it can't be hit (Invincible) */
	Sint8	muteki_timer ;	/* 145: the frames it can't be hit for: a super's start, by its level, or a guard break */
	Uint8	atck_level ;	/* 146: an attack's strength: 0 light, 1 medium, 2 heavy */
	Uint8	atari_ok_bit ;	/* 147: the body boxes its attack hit, one bit each */
	Sint16	damage_new ;	/* 148: its vitality, below 0 once beaten */
	Sint16	damage_old ;	/* 14a: the vitality the bar's red part shows, falling 50 a frame to vitality; a shot's strength at its start */
	Sint16	damage_max ;	/* 14c: its vitality at its most */
	Sint8	shell_no_death ;	/* 14e: a shot's: 1 one that goes on through what it hits, only its no_hit_flag set; 0 one that ends there (pshl_pl_hit, pshl_damage) */
	Sint8	poison_dm_flag ;	/* 14f: set by a hit that holds it, burning (reaction 37, dm_set_poison: the Saika's flame pillar), cleared as it is let go or recovers */
	Uint8	no_hit_flag ;	/* 150: set once its attack may hit no more (its hits or its time used up, a shot gone through), till it is cleared; the computer then ignores the shot */
	Sint8	hs_timer ;	/* 151: the frames it stops for at a hit */
	Sint8	hs_timer2 ;	/* 152: the frames its attacker stops for */
	Sint8	hit_muteki_timer ;	/* 153: the frames a roll or dodge is invincible to hits for (27 a roll, 3 each dodge frame; Athena's teleport 127), as muteki_timer but its own */
	Sint8	shot_one_hit ;	/* 154: a shot's: 1 one that ends at its first hit whatever its vitality, and as the Baigaeshi or the repel takes it */
	Sint8	reflect_flag ;	/* 155: a shot's: set once it is sent back, now the other side's */
	Sint8	pl_catch_prio ;	/* 156: the thrown's: 1 drawn in front of its thrower, 0 behind (its CATCH_POS's front_flag) */
	Sint8	hit_flag ;	/* 157: its attack met: 1 hit or guarded, -1 Just Defended, -2 parried; a shot's -2 or -3 as it meets another; 0 not yet */
	Sint8	shell_vs_refrect ;	/* 158: a shot's: -1 one that sends shots back, 1 one that can be sent back, 0 neither */
	Sint8	baigaeshi_ok ;	/* 159: a shot's: 1 one Yamazaki's Baigaeshi can take */
	Sint8	repel_ok ;	/* 15a: a shot's: 1 one Eagle's repel can take */
	Sint8	jump_flag ;	/* 15b: set while in the air (-1 when knocked there) */
	Uint8	jump_flag_old ;	/* 15c: jump_flag as the frame starts; never read */
	Sint8	sjump_flag ;	/* 15d: the jump: -1 a short hop, 0 a jump, +1 a super jump */
	Sint16	oricom_flag ;	/* 15e: the A groove's Original Combo: its frames left, counted down every 3 and shown in the gauge */
	Uint8	dm_rate ;	/* 160: the character's damage rate: 0 low to 3 high */
	Sint8	all_hit_ok ;	/* 161: 1 its attack also hits a frame with no body (guard -1): set by a few moves for their last blows */
	Sint8	catch_flag ;	/* 162: in a throw: 1 throwing, -1 thrown; the thrower moves first */
	Sint8	counter_flag ;	/* 163: set by a counter hit: hit in its attack; its stun goes up a fifth */
	struct HIT_BOX *head_tbl_ptr ;	/* 164: its body boxes, head, body and foot, x, y, half width and half height, by the frame's pat_tbl_ptr->head */
	struct HIT_BOX *body_tbl_ptr ;	/* 168: by body */
	struct HIT_BOX *foot_tbl_ptr ;	/* 16c: by foot */
	struct HIT_BOX *oshi_tbl_ptr ;	/* 170: its push boxes, by the frame's pat_tbl_ptr->oshi and catch */
	struct HIT_DATA *atck_tbl_ptr ;	/* 174: its attacks, by the frame's attack */
	FRAME_BOX	*pat_tbl_top ;	/* 178: the table pat_tbl_ptr points into, by its HIT NO */
	FRAME_BOX	*pat_tbl_ptr ;	/* 17c: the frame's boxes */
	Sint8	shot_take_end ;	/* 180: a shot's: 1 one that ends as the Baigaeshi or the repel takes it */
	Sint8	ex_chain_flag ;	/* 181: set as it jumps from its attack that hit (Kyosuke's, pl_jump_set): it chains in the air as if air_chain_flag, and its chains keep their cancels */
	Sint8	free3e ;	/* 182: spare, never used */
	Uint8	free3f ;	/* 183: the same */
	Sint8	win_flag ;	/* 184 */
	Uint8	pl_tech_flag ;	/* 185: set by a throw's escape; the bonus for it clears it */
	Sint8	shot_dm_flag ;	/* 186: set as a shot hits it (shl_slow_ck), cleared each frame; never read */
	Uint8	tobi_cnt ;	/* 187 */
	Uint8	dm_dm_cnt ;	/* 188: the hits of the combo it is taking */
	Sint8	shock ;	/* 189: the way it is knocked */
	Uint8	dam_r_no ;	/* 18a: the kind of a hit's reaction, by which it moves */
	Sint8	dam_type ;	/* 18b: the reaction to the hit it is in, -1 none */
	Uint8	damage_back ;	/* 18c: the push-back's table, from the hit's hit_back */
	Uint8	damage_pow ;	/* 18d: the hit of the hold it is caught in, its damage by catch_dm_calc */
	Uint8	elem_disp ;	/* 18e: the element it is shown with: attr_ef's glow and pl_color's colours (5 and 6 a character's own) */
	Uint8	damage_vec ;	/* 18f */
	Sint8	piyo_dis_flag ;	/* 190: set as it is dizzied: no more stun is taken till it recovers */
	Uint8	dm_chr_dir_fix ;	/* 191: set by its move (a hold, a throw): the one it hits keeps facing as it was (dm_chr_dir_set) */
	Sint8	guard_buff ;	/* 192: set as it guards a hit, which the hit's HIT_ST keeps; a KO through a guard (calc_die_set) and the KO's slow-down go by it */
	Uint8	catch_dm_flag ;	/* 193: set as a throw takes it (catch_out, catch_out2), cleared by a hit or as it recovers; never read */
	Uint8	no_catch_cnt ;	/* 194: the frames it can't be thrown for (Catch Invincible) */
	Uint8	combo_max_cnt ;	/* 195: the most hits of its combos */
	Uint8	pl_damage_flag ;	/* 196: set as it is hit or thrown, cleared as it recovers; its effects end by it */
	Uint8	no_hit_back ;	/* 197: set by some moves (supers, the Psycho Crusher, a shot's throw) and a landing after a fall: against the screen's edge it pushes the opponent back only while one of the two has it clear (pl_range_ck) */
	Sint8	shl_hit_flag ;	/* 198: its shot met, as hit_flag: 1 hit, 2 a super's hit, -1 guarded or parried, -2 a super's guarded; -1 or -2 also on the one a shot hits */
	Uint8	dm_elem ;	/* 199: the element of the hit it took, while it lasts */
	Uint8	blade_use ;	/* 19a: set for a fighter whose attacks cut, a blade's or claws': its hits sound as cuts; Vega's goes with his claw, which the Bloody High Claw needs */
	Uint8	pl_guard_req ;	/* 19b: set by a super's start (super_nando) and some specials: the computer dodges it (YOKE, a dodge) */
	Uint8	sit_grd_req ;	/* 19c: set by an attack that must be guarded crouching */
	Uint8	unk_19d ;	/* 19d */
	Sint8	pl_piyo_flag ;	/* 19e: set while it is dizzy */
	Uint8	pl_oshi_flag ;	/* 19f: set on both as their push boxes meet (oshi_check) */
	Uint8	pl_oshi_prio ;	/* 1a0: set by a move, a roll, a dash or a throw, for the frame: it pushes the other and not the other way (oshi_move clears it) */
	Uint8	hit_type ;	/* 1a1: the atck_type of the attack that last hit it, which can't hit it again till it is out (hit_type_clr) */
	Uint8	stun_point ;	/* 1a2: its stun, from the hits it takes */
	Uint8	stun_max ;	/* 1a3: the stun that dizzies it */
	Uint8	hit_back_req ;	/* 1a4: set as it bounces back off the one it hit (Blanka's rolls, Cammy's Spike and EX): against the screen's edge it then pushes the other off even in the air */
	Sint8	guard_break_flag ;	/* 1a5: set as its guard breaks (guard_point below 0) */
	Sint8	grd_disable ;	/* 1a6: a guard break's frames (60), counted down on the ground; guard_break_flag cleared at 0 */
	Sint8	j_grd_disable ;	/* 1a7 */
	Uint8	pl_special_req ;	/* 1a8: set while its super combo's start stops the fight; the other side waits */
	Uint8	reversal_flag ;	/* 1a9: set the frame a reversal starts, for its bonus; cleared each frame */
	Uint8	reversal_ok ;	/* 1aa: set as a hit's reaction ends (move1_exit_set): the next move it starts is a reversal */
	Uint8	guard_rec_wait ;	/* 1ab: frames after a hit before the guard comes back (120) */
	Sint8	guard_max ;	/* 1ac: its guard at its most: 48, less in the grooves that parry or Just Defend */
	Sint8	guard_point ;	/* 1ad: its guard, broken below 0 */
	Sint8	guard_rec_timer ;	/* 1ae: frames to the guard's next point, by its level (gc_ctr_set) */
	Uint8	cancel_flag ;	/* 1af */
	Uint8	fdash_flag ;	/* 1b0: a dash forward asked for */
	Uint8	bdash_flag ;	/* 1b1: a dash back asked for */
	Sint8	chain_flag ;	/* 1b2: set as its attack starts as a chain (pl_touroku): it gives no stun and half the guard damage, and leaves no esc_cancel_cnt */
	Uint8	pl_atck_flag ;	/* 1b3: set while it is in an attack, normal or special; the computer dodges by it */
	Sint8	down_timer ;	/* 1b4: the frames it lies down for */
	Uint8	out_range_flag ;	/* 1b5: set by a move while the screen's edges do not hold it */
	Uint8	scr_stop_req ;	/* 1b6: set by a move while the screen holds still */
	Sint8	hit_back_timer ;	/* 1b7: the frames it has been pushed back for */
	Uint8	pl_appear_end ;	/* 1b8: set as the round starts, cleared as its entrance ends (FIGHT_SET); the round is called once both are clear */
	Uint8	pl_rensya_flag ;	/* 1b9: set while its attack is one the computer need not dodge (em_guard_sub): a light attack pressed again (pl_rensya), a mashed special kept going, a charge held, a super's rush */
	Uint8	pl_chr_dir ;	/* 1ba: 1 when the opponent is on its right (at a higher x), kept while they are within 8 (chr_dir_sub) */
	Uint8	pl_stand_flag ;	/* 1bb: 0 standing, 1 crouching (STAND) */
	Uint8	pl_dm_cnt ;	/* 1bc: counted at each hit's place (hit_mark_set), cleared as the round starts; never read */
	Uint8	nage_no_P ;	/* 1bd: the throw tried with HP */
	Uint8	nage_no_K ;	/* 1be: the throw tried with HK */
	Uint8	nage_no_AP ;	/* 1bf: and in the air */
	Uint8	nage_no_AK ;	/* 1c0: and in the air */
	Sint8	block_nml ;	/* 1c1: the frames a parry high, low or in the air is ready */
	Sint8	block_sit ;	/* 1c2 */
	Sint8	block_jmp ;	/* 1c3 */
	Sint8	block_nml_ng ;	/* 1c4: and the frames before each can be tried again */
	Sint8	block_sit_ng ;	/* 1c5 */
	Sint8	block_jmp_ng ;	/* 1c6 */
	Uint8	unk_1c7[0x1ca - 0x1c7] ;
	Sint8	jd_nml ;	/* 1ca: the frames a Just Defend high, low or in the air is ready */
	Sint8	jd_sit ;	/* 1cb */
	Sint8	jd_jmp ;	/* 1cc */
	Sint8	jd_nml_ng ;	/* 1cd: and the frames before each can be tried again */
	Sint8	jd_sit_ng ;	/* 1ce */
	Sint8	jd_jmp_ng ;	/* 1cf */
	Sint8	catch_prio_keep ;	/* 1d0: set as its throw takes hold (catch_out, catch_out2) till pl_to_clr; pl_yusen_set leaves its priority alone meanwhile */
	Uint8	esc_cancel_cnt ;	/* 1d1: frames (2) after an attack is cancelled into (cancel_time_set) in which a roll or another cancel is still taken */
	Sint8	aerial_timer ;	/* 1d2: frames from a hit, by its data (19), in which it can be juggled past an attack's limit (tobi_cnt) */
	Sint8	keep_r_no1 ;	/* 1d3: its routine_1 to routine_3 when it was hit */
	Sint8	keep_r_no2 ;	/* 1d4 */
	Sint8	keep_r_no3 ;	/* 1d5 */
	Uint8	down_flag ;	/* 1d6: set on the one thrown as it is slammed down or let go */
	Uint8	hit_back_flag ;	/* 1d7: set on a frame it is pushed back (hit_back_sub) */
	Uint8	pl_sleep_flag ;	/* 1d8: set as it is left lying down, alive or KOed (a throw letting it go, a knock-down's landing), cleared as it gets up (pl_dm44); never read */
	Uint8	grd_cancel_flag ;	/* 1d9: set by a guard cancel (pl_gc_set), till the bonus for it; its colour flashes meanwhile */
	Uint8	pl_shl_cnt ;	/* 1da: the shots of its own out */
	Uint8	pl_ism_flag ;	/* 1db: the groove chosen, copied as the round starts: 0 C to 5 K, 6 and 7 the bosses' (o1, o2) */
	Sint8	pl_blk_flag ;	/* 1dc: 1 after a parry, -1 after a Just Defend, till the bonus for it */
	Uint8	win_pause_no ;	/* 1dd: the win pose, picked at random of 6; some characters pick by the opponent */
	Uint8	sp_cancel_flag ;	/* 1de */
	Sint8	pl_yure_timer ;	/* 1df: the frames it shakes for, pl_yure_x turned each frame */
	Sint8	nage_status ;	/* 1e0: the throw's button: 0 a punch's, 1 a kick's */
	Uint8	pl_nando ;	/* 1e1: the computer's level, Sys->nando's (16 for a player, 31 for Shin Gouki) */
	Sint8	ukemi_disable ;	/* 1e2: set while a throw on it can't be escaped (pl_move31): a super's throw, a dizzy; set and cleared by many of its acts */
	Uint8	pl_touroku_flag ;	/* 1e3: set as an attack of its own chains (with chain_flag), kept till it lands, jumps again or is hit; never read */
	Uint8	kabe_flag ;	/* 1e4 */
	Uint8	pl_sex ;	/* 1e5: 1 for a woman (pl_sex_tbl) */
	Sint16	sp_gauge ;	/* 1e6: the groove's power gauge (gauge.c): the C groove's 56 a level, the N groove's 72 a stock, full at 144 in A, 192 in P, 100 in S and 72 in K */
	Sint8	sp_gauge_lv ;	/* 1e8: the gauge's charge level, 0 to 15, which picks sp_gauge_timer */
	Sint8	run_dash_flag ;	/* 1e9: its dash: -1 a run, else a step; 0 none */
	Sint8	down_escape_ok ;	/* 1ea: 1 in a groove that falls safely */
	Sint8	down_delay_flag ;	/* 1eb */
	Sint8	roll_flag ;	/* 1ec: 1 in a groove that rolls, -1 in the one that dodges */
	Sint8	gauge_type ;	/* 1ed: the groove: 0 C, 1 A, 2 P, 3 S, 4 N, 5 K */
	Sint8	chain_combo_flag ;	/* 1ee: 1 in a groove whose attacks chain */
	Sint8	blocking_flag ;	/* 1ef: 1 in the groove that parries */
	Sint8	just_defence_ok ;	/* 1f0: 1 in the groove that makes Just Defends */
	Sint8	air_guard_flag ;	/* 1f1: 1 in a groove that guards in the air */
	Sint8	small_jump_flag ;	/* 1f2: 1 in a groove with small jumps */
	Sint8	all_cancel_ok ;	/* 1f3: 1 in a groove whose attacks all cancel (ALL CANCEL) */
	Sint8	super_cancel_flag ;	/* 1f4: 1 in a groove whose specials cancel into supers */
	Sint8	gc_attack_ok ;	/* 1f5: 1 in a groove whose guard cancel is an attack (6 MP MK) */
	Sint8	gc_roll_ok ;	/* 1f6: 1 in a groove whose guard cancel is a roll */
	Sint8	air_chain_flag ;	/* 1f7: 1 in a groove whose jumps take a kept attack */
	Sint8	sp_chain_flag ;	/* 1f8: set as a super starts cancelled out of another move: 1 out of a special or a C groove level 1 super; the juggle count starts again and no groove effect is drawn. On the Dreamcast one out of a special takes 2 and keeps the effect */
	Sint8	yusen_flag ;	/* 1f9: set by a move to draw it over pl_yusen_set: -1 in front of the opponent, 1 behind */
	Sint8	no_piyo_flag ;	/* 1fa: set by its move: its hits give no stun */
	Uint8	pl_dead_vc ;	/* 1fb: its KO: 1 beaten (its cry made once), 2 the KO scored, 3 the slow-down started, 4 the KO voice played; no hits while either is set */
	Uint8	atck_status ;	/* 1fc: its attack's stance: 0 standing, 1 crouching, 2 in the air */
	Uint8	atck_kind ;	/* 1fd: an attack's button: 0 a punch, 1 a kick */
	Uint8	back_stop ;	/* 1fe: frames the push-back does not move it: 127 after a Just Defend */
	Uint8	atemi_disable ;	/* 1ff: set by a super whose attack no counter move takes; cleared as each attack starts */
	Sint16	timer ;	/* 200: TIMER: a move's own count; a dizzy's frames (KIZETU TIME) */
	Uint16	pl_chr_prio ;	/* 202: the weight pl_yusen_set gives its act; the higher is drawn in front */
	Uint16	pl_sp_kind ;	/* 204: the special move */
	Sint16	em_target_dist ;	/* 206: the distance to the opponent */
	Uint16	chain_sw ;	/* 208: the buttons pressed (0x10, 0x400) */
	Uint16	atck_lever ;	/* 20a: the stick and buttons its move started with (4 forward, 0x70 the kicks): pl_sw_buff.new each frame, or the computer's attack's */
	Sint16	power_up_flag ;	/* 20c: the frames left of its MAX (1080), 0 none */
	Sint16	pl_piyo_ctr ;	/* 20e: frames after a hit until stun_point is cleared */
	Sint16	pl_yure_x ;	/* 210: added to x where it is drawn, as it shakes */
	Sint16	land_pos ;	/* 212: the floor's height */
	Uint16	chrno ;	/* 214: the group of pl_char_set's animation */
	Sint8	pl_dead_vc_time ;	/* 216: the frames from the KO's slow-down to its voice (3) */
	Sint8	down_esc_disable ;	/* 217: set when it can't fall safely (down_esc_ck): from the hit's data (17), a super's hit or a dizzy */
	Sint16	hit_mark_x0 ;	/* 218: where the boxes met (hit_range_ck): x of the attack's box, x of the body's, then their y */
	Sint16	hit_mark_x1 ;	/* 21a */
	Sint16	hit_mark_y0 ;	/* 21c */
	Sint16	hit_mark_y1 ;	/* 21e */
	Uint16	head_x0 ;	/* 220: where an attack last met its head box: the attack box's x and y (hit_mark_x0, hit_mark_y0), */
	Uint16	head_y0 ;	/* 222 */
	Uint16	head_x1 ;	/* 224: and the head box's (hit_mark_x1, hit_mark_y1) */
	Uint16	head_y1 ;	/* 226 */
	Uint16	body_x0 ;	/* 228: the same for its body box */
	Uint16	body_y0 ;	/* 22a */
	Uint16	body_x1 ;	/* 22c */
	Uint16	body_y1 ;	/* 22e */
	Uint16	foot_x0 ;	/* 230: and its foot box */
	Uint16	foot_y0 ;	/* 232 */
	Uint16	foot_x1 ;	/* 234 */
	Uint16	foot_y1 ;	/* 236 */
	Uint16	head_dist ;	/* 238: and how far apart they were, in x and y, for each: the nearest is taken (hit_mark_set) */
	Uint16	body_dist ;	/* 23a */
	Uint16	foot_dist ;	/* 23c */
	Sint16	oricom_timer ;	/* 23e: frames to the Original Combo timer's next count, every 3 */
	Sint32	char_index ;	/* 240: and its number in the group */
	Uint8	unk_244[0x248 - 0x244] ;
	Sint8	chouhatsu_flag ;	/* 248: set by a taunt */
	Uint8	orig_cancel_ng ;	/* 249: set by a move the Original Combo can't cancel out of: a super, a teleport; cleared as it ends */
	Sint16	pinch_vital ;	/* 24a: the vitality below which it is weak, 30% of its most */
	Sint8	sp_gauge_timer ;	/* 24c: the frames to the charge's next point, or the gauge's next fall */
	Sint8	catch_out_flag ;	/* 24d: set as a normal throw's hit makes it invincible: the next hit (pl_dm_to_clr) keeps its invincibility */
	Sint8	block_extra ;	/* 24e: frames in which it parries what comes: 6 after each parry, and the training dummy's by its setting (Sys's guard_type 4 always, 5 half the time) */
	Sint8	auto_jd_timer ;	/* 24f: the same for a Just Defend (guard_type 6 and 7) */
	Sint16	hit_mark_x ;	/* 250: the hit's place, half way between the boxes */
	Sint16	hit_mark_y ;	/* 252: and its y */
	Sint8	no_dm_flag ;	/* 254: set when a move of its own took the hit, a counter, a parry or a Just Defend: no damage and no score for it (atemi_ok_flag) */
	Sint8	atemi_bonus ;	/* 255: a counter move's bonus to come: 1 an attack caught (5000), -1 a shot sent back (3000) */
	Sint8	counter_req ;	/* 256: set with counter_flag, till the bonus for it */
	Sint8	win_cancel_timer ;	/* 257: the frames before the win pose */
	Sint8	blocking_now ;	/* 258: set by a parry: the commands are read afresh till its pose starts (pl_mv0D) */
	Sint8	ori_muteki_timer ;	/* 259: the frames (14) it can't be hit or thrown for after its custom combo starts */
	Sint8	guard_gauge_mode_old ;	/* 25a: on the Dreamcast, the side's Sys->guard_gauge_mode it last took */
	Sint8	gc_1st ;	/* 25b */
	COM_WORK	sys_com_w[13] ;	/* 25c: the shared commands' works (pl_com.c): the dashes forward and back, the super jump, the stick down or up twice, two buttons together (5 to 11) and the start button (12, which pl_main leaves) */
	COM_WORK	com_w[24] ;	/* 2c4: the special moves' commands */
	Sint32	catch_ang ;	/* 384: the angle it is held at in a throw, from the hold's place, 16 bits; disp_ang follows it */
	const JUMP_SPD_TBL	*jp_rate_ptr ;	/* 388: the jump's speeds and their changes, for each way */
	const Sint32	*walk_spd_tbl ;	/* 38c: the walk's speeds, forward and back */
	const Sint32	*dash_rate_ptr ;	/* 390: a step dash's speeds and their changes, x, y, gx and gy, forward then back (pl_dash_spd_tbl) */
	const Sint32	*escape_rate_ptr ;	/* 394: the roll's speeds, forward and back (pl_roll_spd_tbl) */
	const Sint32	*run_spd_tbl ;	/* 398: the run's speed (pl_run_spd_tbl) */
	struct HIT_DATA *hit_adrs_buff ;	/* 39c: the attack that hit it */
	struct PLAYER_WORK *hit_pl_buff ;	/* 3a0: the work whose attack it was */
	Sint32	*char_tbl ;	/* 3a4: the animations' groups, offsets in the fighter's data */
	struct FRAME_ACT *frame_act ;	/* 3a8: the frame's, in frame_act_tbl by its zip_no */
	struct FRAME_ACT *frame_act_tbl ;	/* 3ac: the table frame_act points into */
	struct PLAYER_WORK *pl_shl_adrs ;	/* 3b0: a shot of its own, while it is out */
	struct PLAYER_WORK *vs_player ;	/* 3b4: the opponent */
	Uint8	unk_3b8[0x3c4 - 0x3b8] ;
	Uint8	local_work[0x20] ;	/* 3c4: the character's own work */
	Uint8	unk_3e4[0x494 - 0x3e4] ;
	Uint8	em_r_no_0 ;	/* 494: the computer's (EM_R_NO): the step of its mode */
	Uint8	em_r_no_1 ;	/* 495: the step of its script */
	Uint8	em_r_no_2 ;	/* 496: the kind of move a command started, which em_move waits on */
	Uint8	em_r_no_3 ;	/* 497: the wait within the kind */
	Uint8	em_status ;	/* 498: the script set run, 0 to 3: standing by, attacking, dodging and answering (TAIKI, ATCK, YOKE, EYE) */
	Uint8	em_level ;	/* 499: the standing-by script's rank, by the time and the vitality (cpu_level.c) */
	Uint16	em_tbl_status ;	/* 49a: a script's first word: what it does as it gets up (enemy_reset) */
	Uint16	em_r_buff0 ;	/* 49c: the command read: its group in the high byte, 0xff a jump */
	Uint16	em_r_buff2 ;	/* 49e: the command's first word: a distance, a height, a count or an attack; the Skull Diver's wait in its low four bits */
	Uint16	em_r_buff4 ;	/* 4a0: its second: a jump's flags (the low two bits how it jumps in, 0x80 off a wall), or an if's distance */
	Uint16	em_r_buff6 ;	/* 4a2: its third: the distance a jump attacks from */
	Uint8	em_atck_req ;	/* 4a4: em_r_buff4's low seven bits, a jump's kind; never read */
	Uint8	em_dir ;	/* 4a5: the way it walks or dashes: 0 in, 1 out, -1 a dash back */
	Uint8	unk_4a6 ;
	Uint8	em_pick_top ;	/* 4a7: where in a script table its random pick starts */
	Uint8	unk_4a8 ;
	Uint8	em_if_cnt ;	/* 4a9: the ifs of its script it is in */
	Uint8	unk_4aa ;	/* 4aa */
	Uint8	em_eye_flag ;	/* 4ab: the answers it may give, a bit each */
	Uint16	em_tbl_keep ;	/* 4ac: em_tbl_status kept */
	Sint16	em_timer ;	/* 4ae: the frames a command waits, 0 to 255 (EM_TIMER) */
	Sint8	em_eye_no ;	/* 4b0: the answer picked */
	Uint8	em_table_no ;	/* 4b1: the script picked */
	Uint8	em_comb_flag ;	/* 4b2: an attack's request, left for cpu_req_ck */
	Uint8	unk_4b3 ;
	Uint8	em_atck_kind ;	/* 4b4: an attack's kind bits; a throw in the air (1) or an attack in it waits for the height */
	Uint8	yoke_nai_flag ;	/* 4b5: while set, it doesn't answer an attack (em_yoke_ck) */
	Uint8	em_sw_cnt ;	/* 4b6: the selects of its script it is in */
	Uint8	unk_4b7 ;
	Uint16	*em_taiki ;	/* 4b8: where each set's script is: standing by (EM_TAIKI) */
	Uint16	*em_atck ;	/* 4bc: attacking (EM_ATCK) */
	Uint16	*em_yoke ;	/* 4c0: dodging (EM_YOKE) */
	Uint16	*em_eye ;	/* 4c4: answering (EM_EYE) */
	Uint16	*em_read ;	/* 4c8: the script read (EM_READ) */
	Uint16	*em_r_top ;	/* 4cc: the standing-by script's start (EM_R_TOP) */
	Sint8	pl_r_no_0 ;	/* 4d0: the side's entry (ENTRY_WAIT ...); Player_work_init keeps it and what follows */
	Sint8	pl_r_no_1 ;	/* 4d1: the step within it */
	Sint8	pl_r_no_2 ;	/* 4d2: the name entry's cursor, 0 to 3; 5 done */
	Sint8	pl_r_no_3 ;	/* 4d3: the cursor's blink: set while it shows the letter */
	Sint16	pl_cnt0 ;	/* 4d4: the message flash, the continue count, the name entry's time, the game over's */
	Sint16	pl_cnt1 ;	/* 4d6: the message phase, the continue's frames per count, the name entry's idle time */
	Sint16	pl_cnt2 ;	/* 4d8: the letter under the name entry's cursor */
	Sint16	blink_timer ;	/* 4da: frames until the cursor's blink changes */
	Sint8	pl_flag ;	/* 4dc: the side's bit, tested against the system's side masks (entry_flag, sanka_flag ...) */
	Sint8	cont_cnt ;	/* 4dd: the continues, up to 9 */
	Sint8	pl_turbo_speed ;	/* 4de: set to 1 as the side enters (to_game_init); never read */
	Sint8	win_cnt ;	/* 4df: its wins in versus, up to 99; copied to its ranking entry */
	Uint32	cont_credit ;	/* 4e0: the credits counted when the continue started; a coin restarts the count */
	Uint32	cont_remain ;	/* 4e4: and the coins toward the next credit */
	Uint32	score ;	/* 4e8: the points of its rounds */
	Sint32	cont_gp_point ;	/* 4ec: gp_point less 50000, taken on a continue */
	struct SW_WORK *sys_sw_buff ;	/* 4f0: the side's switches, Psw[side] (swapped in the training; the network game's own there); the select and menus read them */
	struct SW_WORK *sw_buff ;	/* 4f4: the switches it is played by this frame: Csw[side], written over by the training, a replay or the network; pl_io_buff comes from them */
	PL_SW	pl_sw_buff ;		/* 4f8: the stick and buttons, left and right turned by the facing (pl_lever_set) */
	PL_SW	pl_sp_buff ;		/* 504: the same turned by pl_chr_dir, the side chr_dir_sub finds */
	PL_SW	pl_io_buff ;	/* 510: as read (1 up, 2 down, 4 and 8 the sides) */
	Sint16	vs_damage_max ;	/* 51c: on the Dreamcast's versus and replays, its vitality at the round's start by the handicap: the most it is refilled to */
	Sint8	code_flag ;	/* 51e: set by BossModeCk, by buttons held at the start: the opponents' grooves and teams then come from the second tables */
	Uint8	unk_51f ;
	Sint8	team_pl_type[4] ;	/* 520: each member of the team's character (its face with snk_groove), -1 after the last */
	Sint8	team_color[4] ;	/* 524: each member's colour */
	Sint8	team_order[4] ;	/* 528: the order they fight in: each place's member, -1 after the last */
	Sint8	team_ratio[4] ;	/* 52c: each member's ratio, less one */
	Sint8	groove ;	/* 530: the groove chosen at the select: 0 C, 1 A, 2 P, 3 S, 4 N, 5 K */
	Sint8	team_cnt ;	/* 531: the members of the team */
	Sint8	team_no ;	/* 532: the member fighting, 0 the first */
	Sint8	my_stage_num ;	/* 533: the fight it has reached, kept in Sys->stage while it plays; in survival, its wins */
	Sint32	gp_point ;	/* 534: its ranking entry's score, 100000 as it enters; on the Dreamcast, survival's score */
	Sint16	keep_sp_gauge ;	/* 538: its gauge as a round ends, given back as the next starts as its groove allows */
	Sint16	keep_damage_new ;	/* 53a: the vitality the next fight starts with, recover_damage added */
	Uint8	stage_tbl_type ;	/* 53c: the arcade route, a row of stage_tbl picked at random */
	Uint8	mode_tbl_type ;	/* 53d: picked at random with stage_tbl_type and cpu_tbl_type as a game starts, cleared by the Dreamcast's select; never read */
	Uint8	cpu_tbl_type ;	/* 53e: the computer's teams' row in com_team_tbl (on the Dreamcast also in survival's surv_enemy_tbl), picked at random; its low bit picks the last boss */
	Sint8	finish_kind ;	/* 53f: the kind of blow that won the round, for its bonus; -1 none */
	Sint8	round_win_cnt ;	/* 540: the rounds it has won */
	Sint8	snk_groove ;	/* 541: 1 in an SNK groove (player_face_type_check), whose faces are the second 48 */
	Sint16	recover_damage ;	/* 542: the vitality given back after a win (recover_hp_calc, and recover_hp_calc_s in the Dreamcast's survival); cleared as a game's fights start */
	Sint16	quick_msg_timer ;	/* 544: on the Dreamcast, the frames its quick message is left on */
	Sint8	quick_msg_no ;	/* 546: and the message, 1 to 6, or 0 */
	Sint8	first_atck_cnt ;	/* 547: the fights the computer struck first in against it; over 5, no hidden fighter (CpuHereCheck) */
	Sint8	provoke_cnt ;	/* 548: the taunts made, up to 99 */
	Sint8	boss_ng_flag ;	/* 549: set when a round of a person's ends by the judges (pl_time_over); then no hidden fighter (CpuHereCheck) */
	Sint16	surv_win_cnt ;	/* 54a: on the Dreamcast, survival's wins, up to 999; copied to its ranking entry */
	Sint8	pl_id ;	/* 54c: the side, 0 or 1; also its CHAR_DATA */
	Sint8	pl_enemy_flag ;	/* 54d: set while the computer plays it */
	Sint8	load_pl_type ;	/* 54e: the member fighting's character, made its pl_type; its part of the data at CHAR_LZ_ADRS */
	Sint8	pl_demo_bit ;	/* 54f: the side's game so far, a bit each: 1 the hidden fighter met, 2 the last boss set, 4 the fourth match's talk had, 8 on the Dreamcast survival's screen seen, 16 survival's winner (its vitality kept), 32 the hidden fighter beaten, 64 a person's side fought it */
	Sint32	*ram_adrs ;	/* 550: its data file */
	Sint8	pl_disp_rank ;	/* 554: the better of pl_sc_rank and pl_vs_rank, 10 for none */
	Sint8	pl_sc_rank ;	/* 555: its place in the score's ranking, 10 for none */
	Sint8	pl_vs_rank ;	/* 556: and in the wins', 10 for none */
	Sint8	ne_dec_flag ;	/* 557: a bit for each letter of the name entered */
	Sint8	appear_flag ;	/* 558: Nakoruru's: 1 after her own entrance, not Mamahaha's, and the win pose that goes with it */
	Uint8	unk_559 ;
	Sint16	super_rcv_time ;	/* 55a: on the Dreamcast's training, the frames after a gauge change before it fills again (120) */
	Uint32	vs_record[3] ;	/* 55c: three counts, cleared as the side enters, not used again */
	Sint8	load_color ;	/* 568: and its colour, copied to pl_color */
	Sint8	load_dm_rate ;	/* 569: and its ratio, copied to dm_rate */
	Uint8	unk_56a[0x56c - 0x56a] ;
	RANK_DATA	rank ;	/* 56c: its ranking entry (on the Dreamcast 8 bytes longer, and so the work) */
	Uint8	unk_584[0x5cc - 0x584] ;
} PLAYER_WORK ;

/* a HIT_DATA's waz_kind */
#define WAZA_NORMAL	0	/* a normal attack */
#define WAZA_SPECIAL	1	/* a special move */
#define WAZA_SUPER	2	/* a super combo */
#define WAZA_NODEATH	3	/* a special that can't KO: it gives no stun, and the max mode doesn't raise its damage */

/* an attack: its box, then its hit data */
typedef struct HIT_DATA {
	HIT_BOX	box ;	/* 000: its place from the fighter's, and its half width and height */
	Uint8	atck_pow ;	/* 008: its damage, below 0x80 (0x80 NoDeath); its stun too when piyo_pnt is 0 */
	Uint8	hit_back ;	/* 009: the hit fighter's damage_back */
	Uint8	atck_vec ;	/* 00a: the hit fighter's damage_vec */
	Sint8	atck_dir ;	/* 00b: the way the hit knocks, xored into the hit fighter's shock; 3 or 4 by the places */
	Sint8	piyo_pnt ;	/* 00c: its stun; -1 none */
	Sint8	dmg_kind ;	/* 00d: the reaction of the fighter it hits */
	Uint8	atck_type ;	/* 00e: the attack's kind */
	Sint8	sound_No ;	/* 00f: the hit's sound (pl_hit_tbl_sd), -1 none; its kind also picks the sparks and the cry (6 to 8 and 21 a blade's) */
	Sint8	hs_kind ;	/* 010: the frames the two stop for, in hs_timer_tbl; -1 none */
	Sint8	sp_point ;	/* 011: the gauge it gives the attacker, 0 by its kind, -1 none (sp_point_set) */
	Sint8	kezuri ;	/* 012: chip damage: 0 for none when it is guarded */
	Sint8	waz_kind ;	/* 013: WAZA_NORMAL to WAZA_NODEATH */
	Sint8	hmk_kind ;	/* 014: below 0, no sparks where it hits or is guarded */
	Sint8	guard_ng ;	/* 015: 1, 2, 4: it can't be guarded standing, crouching, jumping */
	Sint8	block_ng ;	/* 016: and can't be parried */
	Sint8	down_esc ;	/* 017: the hit fighter's down_esc_disable */
	Uint8	air_grd_dis ;	/* 018: 1 it can't be guarded in the air, as a super can't */
	Uint8	aerial_time ;	/* 019: the hit fighter's aerial_timer */
	Sint8	grd_pnt ;	/* 01a: what a guard of it takes from the guard gauge: 0 its damage's, below 0 none */
	Sint8	quake_kind ;	/* 01b: the screen's shake (cam_shake_set), -1 none */
	Uint8	down_timer ;	/* 01c: the hit fighter's down_timer */
	Sint8	slow_type ;	/* 01d: the slow-down it starts (slow_time_set), 0 none */
	Sint8	cancel_ok ;	/* 01e: 1 the move it is part of may always be cancelled (pl_sp_ok_ck_2) */
	Sint8	max_combo ;	/* 01f: the juggle limit, against the hit fighter's tobi_cnt */
} HIT_DATA ;

/* a fighter's state when it was last hit: its routines, its attack's strength and the attack */
typedef struct HIT_ST {
	Uint8	routine_1 ;	/* 000 */
	Uint8	routine_2 ;	/* 001 */
	Uint8	routine_3 ;	/* 002 */
	Uint8	atck_level ;	/* 003: its atck_level then */
	Uint8	atck_hit ;	/* 004: its frame's attack (atck_no) then, 0 none */
	Uint8	guard_buff ;	/* 005: its guard_buff then: set as it guards a hit; a throw's, its opponent's */
} HIT_ST ;


/* the head of a fighter's unpacked data (PL_ADRS's bin_hit): offsets from its start */
typedef struct PL_DATA_HEAD {
	Sint32	frame_act_tbl ;	/* 000: frame_act's */
	Sint32	frame_box_tbl ;	/* 004: the frames' body boxes (frame_box) */
	Sint32	box_tbl ;	/* 008: a table of the offsets of its body boxes (three), push boxes and attacks */
	Sint32	hit_data_tbl ;	/* 00c: its attacks (hit_data), as box_tbl's fifth, from which the code takes them */
	Sint32	catch_pos_tbl ;	/* 010: a table of the offsets of the thrown's places, by the one thrown's character */
	Sint32	unk_14 ;
	Sint32	ef_pos_tbl ;	/* 018: its frames' places for the effects round it, by the frame's ef_pos_no (attr_ef.c, shl47_ef.c) */
	Sint32	box_set_tbl ;	/* 01c: a table of the offsets of other sets of frame boxes, body boxes and attacks (pshl_tbl_set) */
} PL_DATA_HEAD ;

/* the head of a fighter's animations (PL_ADRS's bin_tbl): offsets from its start */
typedef struct PL_CHAR_HEAD {
	Sint32	grp_tbl ;	/* 000: the fighter's own, a table of its groups (char_tbl) */
	Sint32	unk_04 ;
	Sint32	shot_tbl ;	/* 008: its shots', a table for shell_char_set */
	Sint32	ef_tbl ;	/* 00c: its effects', a table for ef_char_set */
	Sint32	unk_10 ;
} PL_CHAR_HEAD ;

/* where a fighter holds the one it throws, at one of its frames (the frame's catch_no) */
typedef struct CATCH_POS {
	Sint16	x, y ;		/* 000: from the thrower's place */
	Uint8	rl_flag ;	/* 004: turned from the thrower's facing */
	Sint8	front_flag ;	/* 005: 1 the thrown is drawn in front of the thrower, 0 behind (its pl_catch_prio) */
	Uint8	no ;		/* 006: the thrown's picture (catch_char_set) */
	Sint8	angle ;		/* 007: its turn, a 256th of a circle */
} CATCH_POS ;

/* where each of the four pictures round a fighter stands (attr_ef.c), by its frame's ef_pos_no */
typedef struct ATTR_POS {
	Sint16	x, y ;
} ATTR_POS ;

/* a frame's four places, in PL_DATA_HEAD's ef_pos_tbl */
typedef struct ATTR_SET {
	ATTR_POS	pos[4] ;
} ATTR_SET ;

/* where the parts of a fighter's data are, from its file and from what is unpacked from it */
typedef struct PL_ADRS {
	Uint8	*bin_bin ;	/* 000: the file's first four parts: the animations' parts (CHAR_DATA's part) */
	Uint8	*bin_trs ;	/* 004: the sprites (CHAR_DATA's spr); both hold offsets from their own start, moved to addresses */
	Uint8	*bin_plt ;	/* 008: the palettes, six lines for each colour */
	Uint8	*bin_snd ;	/* 00c: the file's fourth part; never read */
	Uint8	*bin_eff ;	/* 010: cleared */
	Uint8	*bin_tbl ;	/* 014: the unpacked data's first three parts: the animations' head (PL_CHAR_HEAD) */
	Uint8	*bin_hit ;	/* 018: the unpacked data's head (PL_DATA_HEAD): the boxes, attacks and holds */
	Uint8	*bin_tem ;	/* 01c: the computer's data: the offsets of its eight parts */
	Uint8	*bin_emt ;	/* 020: its first scripts, standing by, by its rank (em_taiki) */
	Uint8	*bin_ema ;	/* 024: its second, attacking (em_atck) */
	Uint8	*bin_emy ;	/* 028: its third, dodging, by the opponent's frame (em_yoke) */
	Uint8	*bin_eme ;	/* 02c: its answers */
	Uint8	*bin_emr ;	/* 030: its chances (kakuritu_sub) */
	Uint8	*bin_eml ;	/* 034: its sub-scripts (em_readc) */
	Uint8	*bin_em0 ;	/* 038: Geese's offsets of the second, in place of bin_ema's own */
	Uint8	*bin_em1 ;	/* 03c: its eighth; never read */
} PL_ADRS ;
extern void to_game_init( PLAYER_WORK *pl ) ;	/* a side's entry, as it starts the game */
extern void BossModeCk( PLAYER_WORK *pl ) ;
extern void pl_data_load( PLAYER_WORK *pl ) ;	/* its data file read, and its data set */
extern void load_req_player( PLAYER_WORK *pl, int no, int mode ) ;
extern void pl_data_copy( PLAYER_WORK *pl ) ;
extern int demo_face_lr_check( int no, int side, int col ) ;
extern void load_player_face( int side ) ;	/* the files of the sides' team members, by the sides' bits */
#ifdef CVS2_REV2
extern void load_req_player_face( int side ) ;	/* the same, queued */
extern void load_req_player_face_once( PLAYER_WORK *pl, int no ) ;	/* a member's fighter file queued */
#endif

/* a cell of a CHAR_DATA's textures: the part it holds, and the frames it is kept unused */
typedef union CHAR_CACHE {
	Uint32	all ;
	struct {
		Uint16	no ;	/* the part's number plus 1, 0 for none */
		Sint16	timer ;
	} s ;
} CHAR_CACHE ;

/* a fighter's character data, set up from its files */
typedef struct CHAR_DATA {
	Sint32	*data ;		/* 000: the data file */
	Uint8	**part ;	/* 004: each part: its size, its size in the texture, and its packed texels */
	Sint16	**spr ;		/* 008: each picture: how many parts, and each one's place, flips and palette */
	CHAR_CACHE	*cache ;	/* 00c: 0x100 cells of 8x8, 0xc0 of 16x16 and 0x80 of 32x32 */
	Sint32	tex_no ;	/* 010: its first strip texture: 4 of 8x8 cells, 12 of 16x16, 32 of 32x32 */
} CHAR_DATA ;


/* the after-images of a fighter's groove (grv_ef.c): a place the fighter was at */
typedef struct AFTER_IMG {
	Sint16	pos_x, pos_y ;		/* 000 */
	Sint16	pno ;		/* 004: its picture */
	Sint16	chr_dir ;	/* 006 */
	struct AFTER_IMG *next ;	/* 008: the next in the ring */
} AFTER_IMG ;

extern Sint32 char_tex_load( Sint32 no, void *src, Sint32 ofs, Sint32 size ) ;
extern void char_init( CHAR_DATA *cd ) ;
extern void char_data_set( CHAR_DATA *cd, Uint8 **part, Sint16 **spr ) ;
extern void char_tex_free( void ) ;
extern void char_cache_move( CHAR_DATA *cd ) ;
extern void char_disp( CHAR_DATA *cd, int no, int col, Uint32 argb ) ;	/* picture no drawn, from palette line col */
/* draw_type: how obj_disp draws a work's model, and how a sprite or box is drawn */
#define OBJ_POS			0x0001	/* placed at pos */
#define OBJ_ROT_X		0x0002	/* turned on x by rot.x */
#define OBJ_ROT_Y		0x0004	/* turned on y by rot.y */
#define OBJ_ROT_Z		0x0008	/* turned on z by rot.z */
#define OBJ_SCALE		0x0010	/* scaled by scale */
#define OBJ_TRNSL		0x0020	/* drawn see-through at col.a */
#define OBJ_TRNSL_MODE	0x0040	/* blended by its own src_mode and dst_mode */
#define OBJ_FACE_X		0x0080	/* turned on x to face the camera */
#define OBJ_FACE_Y		0x0100	/* turned on y to face the camera */
#define OBJ_FADE		0x0400	/* its own fade colour, col */
#define OBJ_SCREEN		0x0800	/* on the screen: moved with the camera as far as it is deep */
#define OBJ_BASE_MTX	0x1000	/* placed on base_mtx */
#define OBJ_ML			0x2000	/* drawn by nlObjPutMLUseViewMatrix */
#define OBJ_UV_SCROLL	0x4000	/* its texture scrolled */
#define OBJ_SPR_TBL		0x8000	/* drawn as a table of sprites (spr_tbl_disp) */
#define OBJ_BOX			0x10000	/* drawn as a box (scr_box_disp) */
#define OBJ_BOX_R		0x40000	/* drawn as a box turned round (scr_box_disp_r) */

#define PRIO_MAX	8	/* the sprites' draw priorities */
#define W_PL		0xff	/* chain_no: a fighter */

/* pl_r_no_0: a side's entry */
#define ENTRY_WAIT	0
#define ENTRY_PLAY	1
#define ENTRY_CONT	2	/* continue? */
#define ENTRY_NAME	3	/* name entry */
#define ENTRY_OVER	4	/* game over */
extern void pl_disp( PLAYER_WORK *w ) ;
extern void ef_disp( PLAYER_WORK *w ) ;
extern void spr_obj_disp( PLAYER_WORK *w ) ;
extern void flash_disp( void ) ;
extern void spr_tbl_disp( PLAYER_WORK *w ) ;
extern void scr_box_disp( PLAYER_WORK *w ) ;
extern void scr_box_disp_r( PLAYER_WORK *w ) ;
extern void pl_data_set( PLAYER_WORK *pl ) ;
#ifdef CVS2_REV2
extern void net_patch_overlay_tbl( void *dat, Sint8 no ) ;	/* the Dreamcast's changes to character no's data (the US disc's does nothing) */
#endif

/* the works and their lists (hit_work.c) */
#define WORK_MAX	300	/* works in the pool */
#define WORK_SIZE	0x144	/* each one's size */
typedef struct { Uint8 buff[WORK_SIZE]; } WORK_BUFF ;	/* one work of the pool */
#define LIST_MAX	10	/* lists of works */
#define SHOT_MAX	32	/* the shots' works */
#define SHOT_LIST_MAX	1	/* lists of shots */
#define SHOT_SIZE	0x184
typedef struct { Uint8 buff[SHOT_SIZE]; } SHOT_BUFF ;
#define W_SHOT		0x80	/* chain_no: a shot, in shot list chain_no & 0x7f */
extern void Work_chain_init( Uint8 chain_no ) ;	/* every work of a list given back */
extern PLAYER_WORK *Pull_work( PLAYER_WORK *m_work, Uint8 chain_no, Uint8 flag ) ;	/* a free work, or 0 */
extern void Push_work( PLAYER_WORK *w ) ;	/* gives a work back to the pool */
extern void Hitck_init( void ) ;
extern void shot_list_kill( Uint8 list ) ;
extern void Hitck_move( Uint8 chain_no ) ;
extern PLAYER_WORK *Pull_hitck( PLAYER_WORK *m_work, Uint8 chain_no, Uint8 flag ) ;	/* a free shot's work, list W_SHOT on, or 0 */
extern void Push_hitck( PLAYER_WORK *w ) ;
extern void push_stack( PLAYER_WORK *w ) ;	/* a work put in its priority's draw list */
extern void WorkStackClear( void ) ;
extern void WorkStackSort( void ) ;
extern void Player_trans( void ) ;
extern void Work_trans( Uint8 chain_no ) ;
extern void Hitck_trans( Uint8 chain_no ) ;

/* obj_uv.c: a work's model's texture scrolled by scroll_u and scroll_v before its draw and put back
   after it, and the vertices and materials of a model counted */
extern void obj_uv_scroll( PLAYER_WORK *w ) ;
extern void obj_uv_back( PLAYER_WORK *w ) ;
extern void obj_amb_set( Float amb ) ;
extern void obj_dummy( int no ) ;
extern void obj_trnsl_mode( Sint32 src, Sint32 dst ) ;
extern void obj_disp( PLAYER_WORK *w, Uint8 list ) ;	/* a work's model drawn, as its draw_type says */
extern Float obj_scale_max( VEC3 *scale ) ;
extern void obj_vtx_count( Sint32 *obj, Sint32 *num ) ;
extern void obj_mat_count( Sint32 *obj, Sint32 *num ) ;

/* the screen: its middle and its edges in x, and its scroll (scroll.c) */
typedef struct SCR_WORK {
	Uint8	r_no[4] ;	/* 000: its steps: [0] the scroll's (0 set up, 1 following the fighters, 2 held still); the rest only cleared */
	FIXED	center_x ;	/* 004: the middle of the screen in x, as a fighter's place */
	FIXED	center_y ;	/* 008: and in y */
	Sint32	center_z ;	/* 00c: and in z, cleared with them; never read */
	FIXED	spd_x ;	/* 010: the scroll's speed in x, a quarter of the way to the fighters, 8 at most */
	FIXED	spd_y ;	/* 014: and in y */
	Uint8	unk_18[0x34 - 0x18] ;
	Sint16	limit_l ;	/* 034: the screen's left edge from its middle; the scroll's left end */
	Sint16	limit_r ;	/* 036: its right */
	Sint16	limit_u ;	/* 038: its top, from 224 above the middle; the scroll's highest */
	Sint16	limit_d ;	/* 03a: its bottom */
	Sint8	st_r_no_0 ;	/* 03c: the stage's frame's step (stage_set_move): 0 set up, 1 a frame's wait, 2 the stage's own */
	Sint8	st_r_no_1 ;	/* 03d: the stage's own step; stages 8 and 9, a flash's frames left */
	Sint8	st_r_no_2 ;	/* 03e: stage 7's other look's step */
	Sint8	st_r_no_3 ;	/* 03f: the stage's third step, cleared with the others */
	Sint16	timer0 ;	/* 040: the stage's timer */
	Sint16	timer1 ;	/* 042: the stage's count: stage 3's turn's speed; stage 7's frames into its other look's step, to 12 */
	Uint32	timer2 ;	/* 044: the stage's second timer: stage 3's frames to its next speed */
	Float	ang_timer0 ;	/* 048: stages 1 and 3, a turn */
	Uint8	shake_type ;	/* 04c: the screen's shake (cam_shake_set), 0xff none */
	Sint8	shake_idx ;	/* 04d: its step */
	Sint16	pl_limit_l ;	/* 04e: the screen's left end in the stage, its middle less 192 */
	Sint16	pl_limit_r ;	/* 050: and its right */
	Sint16	shake_x ;	/* 052: the shake's offsets, added to the camera's place */
	Sint16	shake_y ;	/* 054 */
	Sint8	free00 ;	/* 056: spare, never used */
	Sint8	free01 ;	/* 057: the same */
	Sint16	shake_timer0 ;	/* 058: the frames left in its step */
	Sint16	shake_timer1 ;	/* 05a: the frames of each step */
	Sint32	free[20] ;	/* 05c: unused */
} SCR_WORK ;

#if defined( HOST_PORT ) && defined( TARGET_DC )
/* the tag mode's snapback (pl_main.c) */
extern int snap_on( PLAYER_WORK *w ) ;	/* its attack is under way */
extern int snap_charging( PLAYER_WORK *w ) ;	/* or the pose before it */
extern int snap_due( PLAYER_WORK *w ) ;	/* its second button may still come */
extern void snap_charge( PLAYER_WORK *w ) ;
extern int tag_posing( PLAYER_WORK *w ) ;	/* its taunt is a tag's */
extern int snap_slide( PLAYER_WORK *w ) ;
extern struct HIT_DATA *snap_data_get( PLAYER_WORK *a, PLAYER_WORK *w, struct HIT_DATA *hd ) ;
extern void snap_hit( PLAYER_WORK *w ) ;
#endif

#endif

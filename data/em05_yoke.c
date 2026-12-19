/* Dhalsim (fighter 05): the computer's play, its third scripts, dodging. A part of EM05_DAT.BIN on
   the Dreamcast; PL_ADRS's bin_emy points here.

   em05_yoke_tbl         a picker for each of the opponent's frames, by its frame_act's yoke_no
                         (yoke_reset)
   em05_yoke_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em05_yoke_pick_NN_sc  the picker's scripts, which its numbers pick
   em05_yoke_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em05_yoke_tbl[];
extern const Uint8 em05_yoke_pick_00[], em05_yoke_pick_01[], em05_yoke_pick_02[];
extern const Uint16 *const em05_yoke_pick_00_sc[], *const em05_yoke_pick_01_sc[],
	*const em05_yoke_pick_02_sc[];
extern const Uint16 em05_yoke_00[], em05_yoke_01[], em05_yoke_02[], em05_yoke_03[], em05_yoke_04[],
	em05_yoke_05[], em05_yoke_06[];

const Uint8 *const em05_yoke_tbl[] = {
	em05_yoke_pick_00, em05_yoke_pick_01, em05_yoke_pick_02,
};

/* yoke_no 0 */
const Uint8 em05_yoke_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  3,  3,
};

const Uint16 *const em05_yoke_pick_00_sc[] = {
	em05_yoke_00, em05_yoke_01, em05_yoke_02, em05_yoke_06,
};

const Uint16 em05_yoke_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_GUARD,
	DIST_ATCK,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em05_yoke_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_GUARD_1,
	CMD_IF( IS_FAR( 240 ) ),
		CMD_SPECIAL( 0x0800 ),
	CMD_ELSE,
		DIST_ATCK,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em05_yoke_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 128 ) ),
			CMD_SPECIAL( 0x4820 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x4810 ),
		CMD_ENDIF,
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_JUMP( 0x4602, 0xff02, 5 ),
		CMD_ELSE,
			CMD_JUMP( 0x0602, 0xff02, 30 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* yoke_no 1 */
const Uint8 em05_yoke_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,
	/* em_pick_top 64 */
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,
};

const Uint16 *const em05_yoke_pick_01_sc[] = {
	em05_yoke_03, em05_yoke_03, em05_yoke_06,
};

const Uint16 em05_yoke_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 216 ) ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0800 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* yoke_no 2 */
const Uint8 em05_yoke_pick_02[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,
	/* em_pick_top 64 */
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,
};

const Uint16 *const em05_yoke_pick_02_sc[] = {
	em05_yoke_04, em05_yoke_05, em05_yoke_06,
};

const Uint16 em05_yoke_04[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_GUARD,
	ONE_WAIT,
	DIST_ATCK,
	GO_TAIKI,
};

const Uint16 em05_yoke_05[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 96 ) ),
		CMD_GUARD_1,
	CMD_ELSE,
		CMD_GUARD,
	CMD_ENDIF,
	ONE_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_GAUGE( 48 ) ),
			ANSWER_STOP,
			EM_HIGH_WAIT( 80 ),
			ANSWER_START,
			CMD_IF( IS_NEAR( 64 ) ),
				CMD_SUPER( 0x5090 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x4810 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x4820 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	CMD_SUB( 1 ),
	DIST_ATCK,
	GO_TAIKI,
};

const Uint16 em05_yoke_06[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 128 ) ),
		CMD_ROLL,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

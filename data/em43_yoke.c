/* Haohmaru (fighter 43): the computer's play, its third scripts, dodging. A part of EM2B_DAT.BIN on
   the Dreamcast; PL_ADRS's bin_emy points here.

   em43_yoke_tbl         a picker for each of the opponent's frames, by its frame_act's yoke_no
                         (yoke_reset)
   em43_yoke_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em43_yoke_pick_NN_sc  the picker's scripts, which its numbers pick
   em43_yoke_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em43_yoke_tbl[];
extern const Uint8 em43_yoke_pick_00[], em43_yoke_pick_01[];
extern const Uint16 *const em43_yoke_pick_00_sc[], *const em43_yoke_pick_01_sc[];
extern const Uint16 em43_yoke_00[], em43_yoke_01[], em43_yoke_02[], em43_yoke_03[], em43_yoke_04[],
	em43_yoke_05[], em43_yoke_06[], em43_yoke_07[], em43_yoke_08[], em43_yoke_09[];

const Uint8 *const em43_yoke_tbl[] = {
	em43_yoke_pick_00, em43_yoke_pick_01, em43_yoke_pick_00,
};

/* yoke_no 0, yoke_no 2 */
const Uint8 em43_yoke_pick_00[] = {
	/* em_pick_top 0 */
	 1,  1,  1,  1,  2,  3,  4,  5,  1,  1,  1,  1,  2,  3,  4,  5,
	 1,  1,  1,  1,  2,  3,  4,  5,  1,  1,  1,  1,  2,  3,  4,  5,
	/* em_pick_top 32 */
	 1,  1,  2,  3,  4,  5,  5,  5,  1,  1,  2,  3,  4,  5,  5,  5,
	 1,  1,  2,  3,  4,  5,  5,  5,  1,  1,  2,  3,  4,  5,  5,  5,
	/* em_pick_top 64 */
	 1,  1,  2,  3,  5,  5,  5,  5,  1,  1,  2,  3,  5,  5,  5,  5,
	 1,  1,  2,  3,  5,  5,  5,  5,  1,  1,  2,  3,  5,  5,  5,  5,
};

const Uint16 *const em43_yoke_pick_00_sc[] = {
	em43_yoke_00, em43_yoke_00, em43_yoke_01, em43_yoke_02,
	em43_yoke_03, em43_yoke_04,
};

/* yoke_no 1 */
const Uint8 em43_yoke_pick_01[] = {
	/* em_pick_top 0 */
	 1,  1,  1,  1,  2,  3,  4,  5,  1,  1,  1,  1,  2,  3,  4,  5,
	 1,  1,  1,  1,  2,  3,  4,  5,  1,  1,  1,  1,  2,  3,  4,  5,
	/* em_pick_top 32 */
	 1,  1,  2,  4,  5,  5,  5,  5,  1,  1,  2,  4,  5,  5,  5,  5,
	 1,  1,  2,  4,  5,  5,  5,  5,  1,  1,  2,  4,  5,  5,  5,  5,
	/* em_pick_top 64 */
	 1,  1,  2,  4,  5,  5,  5,  5,  1,  1,  2,  4,  5,  5,  5,  5,
	 1,  1,  2,  4,  5,  5,  5,  5,  1,  1,  2,  4,  5,  5,  5,  5,
};

const Uint16 *const em43_yoke_pick_01_sc[] = {
	em43_yoke_09, em43_yoke_05, em43_yoke_06, em43_yoke_07,
	em43_yoke_08, em43_yoke_09,
};

const Uint16 em43_yoke_00[] = {
	RC_RESTART,
	CMD_GUARD,
	ONE_WAIT,
	GO_TAIKI,
};

const Uint16 em43_yoke_01[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_NEAR( 160 ) ),
		CMD_ROLL,
		CMD_IF( IS_CHANCE( 10 ) ),
			CMD_SUB( 4 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_02[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_EM_ATCK ),
		CMD_SUB( 0 ),
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_NEAR( 80 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_RANDOM ),
						CMD_SUB( 0 ),
					CMD_ELSE,
						CMD_ROLL,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SUB( 5 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_CHANCE( 4 ) ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_SUB( 9 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SUB( 8 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_03[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_EM_ATCK ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_ROLL,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 5 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 176 ) ),
				CMD_SUB( 9 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SUB( 1 ),
		CMD_SUB( 8 ),
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_04[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_EM_ATCK ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_ROLL,
					CMD_IF( IS_CHANCE( 10 ) ),
						CMD_SUB( 1 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 5 ),
				CMD_ELSE,
					CMD_SUB( 9 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 176 ) ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_SUB( 5 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SUB( 4 ),
		CMD_IF( IS_NEAR( 48 ) ),
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_SUB( 12 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 9 ),
				CMD_ELSE,
					CMD_SUB( 10 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 9 ),
			CMD_ELSE,
				CMD_SUB( 10 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_05[] = {
	RC_RESTART,
	CMD_GUARD,
	ONE_WAIT,
	GO_TAIKI,
};

const Uint16 em43_yoke_06[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_NEAR( 144 ) ),
		CMD_ROLL,
		CMD_IF( IS_CHANCE( 10 ) ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_SHOT ),
		CMD_ELSE,
			CMD_WAIT( 16 ),
		CMD_ENDIF,
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			EM_SHOT_WAIT( 64 ),
			CMD_ROLL,
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI,
};

const Uint16 em43_yoke_07[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_NEAR( 176 ) ),
		CMD_JUMP( 0x0000, 0x0100, 0 ),
	CMD_ELSE,
		CMD_IF( IS_EM_SHOT ),
		CMD_ELSE,
			CMD_WAIT( 16 ),
		CMD_ENDIF,
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				EM_SHOT_WAIT( 64 ),
				CMD_JUMP( 0x0000, 0x0000, 0 ),
			CMD_ELSE,
				EM_SHOT_WAIT( 128 ),
				CMD_JUMP( 0x0000, 0x0100, 0 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_08[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_NEAR( 176 ) ),
		CMD_SUB( 7 ),
		CMD_SUB( 4 ),
	CMD_ELSE,
		CMD_IF( IS_EM_SHOT ),
		CMD_ELSE,
			CMD_WAIT( 16 ),
		CMD_ENDIF,
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			EM_SHOT_WAIT( 128 ),
			CMD_SUB( 7 ),
			CMD_SUB( 4 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em43_yoke_09[] = {
	RC_RESTART,
	ANSWER_STOP,
	CMD_IF( IS_EM_SHOT ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 5 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM_4 ),
					CMD_ROLL,
				CMD_ELSE,
					CMD_SUB( 6 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_EM_SHOT ),
			CMD_ELSE,
				CMD_WAIT( 16 ),
			CMD_ENDIF,
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 8 ),
			CMD_ELSE,
				EM_SHOT_WAIT( 128 ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 3 ),
					CMD_SUB( 4 ),
				CMD_ELSE,
					CMD_ROLL,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SUB( 1 ),
		CMD_IF( IS_NEAR( 48 ) ),
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_SUB( 12 ),
			CMD_ELSE,
				CMD_SUB( 4 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 128 ) ),
				CMD_SUB( 9 ),
			CMD_ELSE,
				CMD_IF( IS_EM_SHOT ),
				CMD_ELSE,
					CMD_WAIT( 16 ),
				CMD_ENDIF,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 8 ),
				CMD_ELSE,
					EM_SHOT_WAIT( 128 ),
					CMD_SUB( 3 ),
					CMD_SUB( 4 ),
					CMD_SUB( 9 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_START,
	GO_TAIKI, CMD_FILL,
};

/* Sakura (fighter 11): the computer's play, its answers to what the opponent does (em_eye_ck).
   A part of EM0B_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em11_answer_tbl  a script for each answer, by its number (eye_reset)
   em11_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em11_answer_tbl[];
extern const Uint16 em11_answer_00[], em11_answer_01[], em11_answer_02[], em11_answer_03[];

const Uint16 *const em11_answer_tbl[] = {
	em11_answer_00, em11_answer_01, em11_answer_02, em11_answer_03,
	em11_answer_00, em11_answer_00, em11_answer_00, em11_answer_00,
};

/* answer 0, answer 4, answer 5, answer 6, answer 7 */
const Uint16 em11_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM ),
			EM_HIGH_WAIT( 128 ),
			CMD_ATCK( 0x4100 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0810 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x4810 ),
				CMD_SUB( 1 ),
			CMD_ELSE,
				CMD_ATCK( 0x2404 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x0820 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em11_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x0810 ),
			CMD_ELSE,
				CMD_GUARD_1,
				ONE_WAIT,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUPER( 0x5060 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x0810 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x0810 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2820 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
		CMD_SUB( 1 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 2 */
const Uint16 em11_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 96 ) ),
		CMD_IF( IS_NEAR( 40 ) ),
			CMD_SPECIAL( 0x0810 ),
		CMD_ELSE,
			ANSWER_STOP,
			WALK_DIST( 80 ),
			ANSWER_START,
			CMD_JUMP( 0x2200, 0x0102, 20 ),
			CMD_IF( IS_NEAR( 40 ) ),
				ATCK_REQ( 0x2100 ),
				CMD_SPECIAL( 0x0810 ),
			CMD_ELSE,
				CMD_ATCK( 0x4500 ),
				CMD_SPECIAL( 0x0800 ),
			CMD_ENDIF,
		CMD_ENDIF,
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_WAIT( 1 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em11_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_SUB( 4 ),
	ANSWER_STOP,
	CMD_IF( IS_NEAR( 192 ) ),
		WALK_DIST( 96 ),
		CMD_IF( IS_RANDOM_4 ),
			CMD_IF( IS_LEVEL_LE( 28 ) ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ENDIF,
		CMD_ENDIF,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUPER( 0x5060 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x4810 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_SPECIAL( 0x4800 ),
	CMD_ENDIF,
	ANSWER_START,
	CMD_SUB( 1 ),
	CMD_SUB( 4 ),
	GO_TAIKI,
};

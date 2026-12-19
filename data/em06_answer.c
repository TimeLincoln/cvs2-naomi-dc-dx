/* E. Honda (fighter 06): the computer's play, its answers to what the opponent does
   (em_eye_ck). A part of EM06_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em06_answer_tbl  a script for each answer, by its number (eye_reset)
   em06_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em06_answer_tbl[];
extern const Uint16 em06_answer_00[], em06_answer_01[], em06_answer_02[], em06_answer_03[];

const Uint16 *const em06_answer_tbl[] = {
	em06_answer_00, em06_answer_01, em06_answer_02, em06_answer_03,
	em06_answer_00, em06_answer_00, em06_answer_00, em06_answer_00,
};

/* answer 0, answer 4, answer 5, answer 6, answer 7 */
const Uint16 em06_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 0 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0810 ),
		CMD_ATCK( 0x4000 ),
		CMD_SPECIAL( 0x4830 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em06_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0850 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_ATCK( 0x4400 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 144 ) ),
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x0800 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x0810 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x4800 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2810 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				ONE_WAIT,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x0800 ),
					CMD_ATCK( 0x0000 ),
					CMD_SPECIAL( 0x0830 ),
				CMD_ELSE,
					ONE_WAIT,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 2 */
const Uint16 em06_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 80 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_EM_AIR ),
				CMD_SPECIAL( 0x4800 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x0850 ),
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_GUARD,
			CMD_ELSE,
				CMD_SPECIAL( 0x4800 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		WALK_DIST_TIME( 48, 60 ),
	CMD_ENDIF,
	CMD_JUMP( 0x2600, 0x0102, 30 ),
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em06_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_FAR( 176 ) ),
		CMD_ATCK( 0x4500 ),
		CMD_SPECIAL( 0x4800 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_IF( IS_GAUGE( 144 ) ),
			CMD_SUPER( 0x5040 ),
			CMD_SPECIAL( 0x2810 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x4850 ),
			CMD_SPECIAL( 0x0810 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI,
};

/* Vega (the claw) (fighter 08): the computer's play, its answers to what the opponent does
   (em_eye_ck). A part of EM08_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em08_answer_tbl  a script for each answer, by its number (eye_reset)
   em08_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em08_answer_tbl[];
extern const Uint16 em08_answer_00[], em08_answer_01[], em08_answer_02[], em08_answer_03[];

const Uint16 *const em08_answer_tbl[] = {
	em08_answer_00, em08_answer_01, em08_answer_02, em08_answer_03,
};

/* answer 0 */
const Uint16 em08_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM_4 ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 4 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM_4 ),
				CMD_IF( IS_EM_ATCK ),
					CMD_SUB( 0 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x0100 ),
					CMD_ATCK( 0x4100 ),
					CMD_SUB( 8 ),
				CMD_ELSE,
					CMD_ATCK( 0x0500 ),
					CMD_ATCK( 0x4500 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em08_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_IF( IS_RANDOM ),
				CMD_ROLL,
			CMD_ELSE,
				CMD_JUMP( 0x0000, 0xff00, 0 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 96 ) ),
				CMD_SUB( 6 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 8 ),
				CMD_ELSE,
					CMD_SUB( 10 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em08_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 9 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em08_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_CHANCE( 4 ) ),
		CMD_SUB( 9 ),
		CMD_SUB( 14 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_SPECIAL( 0x0800 ),
		CMD_SUB( 6 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

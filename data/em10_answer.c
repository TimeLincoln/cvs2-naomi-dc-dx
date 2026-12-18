/* M. Bison (fighter 10): the computer's play, its answers to what the opponent does
   (em_eye_ck). A part of EM0A_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em10_answer_tbl  a script for each answer, by its number (eye_reset)
   em10_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em10_answer_tbl[];
extern const Uint16 em10_answer_00[], em10_answer_01[], em10_answer_02[], em10_answer_03[];

const Uint16 *const em10_answer_tbl[] = {
	em10_answer_00, em10_answer_01, em10_answer_02, em10_answer_03,
};

/* answer 0 */
const Uint16 em10_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ROLL,
				CMD_IF( IS_CHANCE( 28 ) ),
					CMD_SUB( 4 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 4 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUB( 6 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						ATCK_REQ( 0x0500 ),
						CMD_SUB( 11 ),
					CMD_ELSE,
						CMD_IF( IS_CHANCE( 2 ) ),
							CMD_SUB( 5 ),
						CMD_ELSE,
							CMD_SUB( 13 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em10_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ELSE,
			CMD_SUB( 8 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 4 ) ),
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
					CMD_SUB( 12 ),
				CMD_ELSE,
					CMD_SUB( 11 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em10_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_SUB( 9 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_ATCK( 0x4400 ),
			CMD_SUB( 11 ),
		CMD_ELSE,
			CMD_ATCK( 0x0100 ),
			CMD_SUB( 8 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em10_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_SUB( 9 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0x0100, 0 ),
		CMD_SPECIAL( 0x0820 ),
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUB( 6 ),
		CMD_ELSE,
			CMD_SUB( 11 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

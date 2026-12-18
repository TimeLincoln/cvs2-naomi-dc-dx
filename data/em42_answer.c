/* Hibiki (fighter 42): the computer's play, its answers to what the opponent does (em_eye_ck).
   A part of EM2A_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em42_answer_tbl  a script for each answer, by its number (eye_reset)
   em42_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em42_answer_tbl[];
extern const Uint16 em42_answer_00[], em42_answer_01[], em42_answer_02[], em42_answer_03[];

const Uint16 *const em42_answer_tbl[] = {
	em42_answer_00, em42_answer_01, em42_answer_02, em42_answer_03,
};

/* answer 0 */
const Uint16 em42_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_EM_ATCK ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_IF( IS_GAUGE( 144 ) ),
					CMD_SUB( 9 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SUB( 6 ),
					CMD_ELSE,
						CMD_SUB( 7 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 9 ),
				CMD_ELSE,
					CMD_SUB( 10 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 3 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em42_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_EM_ATCK ),
			CMD_IF( IS_CHANCE( 26 ) ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 6 ),
				CMD_ELSE,
					CMD_SUB( 7 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_IF( IS_RANDOM ),
				CMD_ROLL,
			CMD_ELSE,
				CMD_JUMP( 0x0600, 0xff02, 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_SUB( 10 ),
				CMD_ELSE,
					CMD_SUB( 9 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM_4 ),
					CMD_SUB( 6 ),
					CMD_SUB( 3 ),
				CMD_ELSE,
					CMD_SUB( 12 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 2 */
const Uint16 em42_answer_02[] = {
	RC_RESTART,
	CMD_SUB( 1 ),
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em42_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM_4 ),
		CMD_SPECIAL( 0x0880 ),
	CMD_ENDIF,
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	CMD_IF( IS_GAUGE( 144 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 10 ),
		CMD_ELSE,
			CMD_SUB( 9 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			WALK_NEAR( 48 ),
			CMD_SUB( 2 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

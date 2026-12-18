/* Rugal (fighter 25): the computer's play, its answers to what the opponent does (em_eye_ck). A
   part of EM19_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em25_answer_tbl  a script for each answer, by its number (eye_reset)
   em25_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em25_answer_tbl[];
extern const Uint16 em25_answer_00[], em25_answer_01[], em25_answer_02[], em25_answer_03[];

const Uint16 *const em25_answer_tbl[] = {
	em25_answer_00, em25_answer_01, em25_answer_02, em25_answer_03,
};

/* answer 0 */
const Uint16 em25_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_CHANCE( 24 ) ),
			CMD_IF( IS_CHANCE( 20 ) ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_ROLL,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 7 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUB( 11 ),
			CMD_ELSE,
				CMD_IF( IS_CHANCE( 26 ) ),
					CMD_SUB( 0 ),
				CMD_ELSE,
					CMD_SUB( 3 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 10 ) ),
			CMD_SUB( 5 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_GAUGE( 48 ) ),
						CMD_SUB( 11 ),
					CMD_ELSE,
						CMD_SUB( 10 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_ATCK( 0x0500 ),
					CMD_ATCK( 0x0500 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 1 */
const Uint16 em25_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_CHANCE( 20 ) ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 80 ) ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUB( 11 ),
				CMD_ELSE,
					CMD_SUB( 10 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em25_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 16 ),
		CMD_ELSE,
			CMD_SUB( 17 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em25_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 48 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x08a0 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUB( 11 ),
		CMD_ELSE,
			CMD_SUB( 10 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUB( 15 ),
		CMD_ELSE,
			CMD_SUB( 17 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

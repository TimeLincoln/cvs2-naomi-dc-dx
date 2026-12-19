/* Yun (fighter 44): the computer's play, its answers to what the opponent does (em_eye_ck). A
   part of EM2C_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em44_answer_tbl  a script for each answer, by its number (eye_reset)
   em44_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em44_answer_tbl[];
extern const Uint16 em44_answer_00[], em44_answer_01[], em44_answer_02[], em44_answer_03[];

const Uint16 *const em44_answer_tbl[] = {
	em44_answer_00, em44_answer_01, em44_answer_02, em44_answer_03,
};

/* answer 0 */
const Uint16 em44_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_CHANCE( 20 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_ROLL,
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_EM_ATCK ),
				CMD_SUB( 0 ),
			CMD_ELSE,
				CMD_SUB( 15 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 12 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM_4 ),
				CMD_IF( IS_EM_ATCK ),
					CMD_SUB( 0 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_GAUGE( 144 ) ),
						CMD_IF( IS_RANDOM ),
							CMD_SUB( 19 ),
						CMD_ELSE,
							CMD_SUB( 7 ),
						CMD_ENDIF,
					CMD_ELSE,
						CMD_ROLL,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SUB( 14 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em44_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_CHANCE( 20 ) ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_IF( IS_NEAR( 64 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_SUB( 19 ),
					CMD_ELSE,
						CMD_SUB( 7 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SUB( 6 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 11 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em44_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 28 ) ),
				CMD_SPECIAL( 0x0870 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* answer 3 */
const Uint16 em44_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_IF( IS_GAUGE( 144 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 19 ),
			CMD_ELSE,
				CMD_SUB( 7 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SUB( 12 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 3 ) ),
			CMD_CHARGE( 128 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0870 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_SUB( 12 ),
	GO_TAIKI, CMD_FILL,
};

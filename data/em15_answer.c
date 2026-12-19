/* Evil Ryu (fighter 15): the computer's play, its answers to what the opponent does
   (em_eye_ck). A part of EM0F_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em15_answer_tbl  a script for each answer, by its number (eye_reset)
   em15_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em15_answer_tbl[];
extern const Uint16 em15_answer_00[], em15_answer_01[], em15_answer_02[], em15_answer_03[];

const Uint16 *const em15_answer_tbl[] = {
	em15_answer_00, em15_answer_01, em15_answer_02, em15_answer_03,
};

/* answer 0 */
const Uint16 em15_answer_00[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_CHANCE( 20 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_SUB( 20 ),
			CMD_ELSE,
				CMD_SUB( 0 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SUB( 10 ),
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
					CMD_IF( IS_GAUGE( 144 ) ),
						CMD_SUB( 7 ),
					CMD_ELSE,
						CMD_SUB( 10 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SUB( 19 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em15_answer_01[] = {
	RC_RESTART,
	CMD_IF( IS_CHANCE( 20 ) ),
		CMD_IF( IS_EM_ATCK ),
			CMD_SUB( 0 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 20 ),
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 144 ) ),
				CMD_SUB( 7 ),
			CMD_ELSE,
				CMD_SUB( 10 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em15_answer_02[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_SUB( 14 ),
	CMD_ELSE,
		CMD_JUMP( 0x0000, 0xff00, 0 ),
		CMD_SUB( 9 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em15_answer_03[] = {
	RC_RESTART,
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_SUB( 14 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0860 ),
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 112 ) ),
		CMD_SUB( 7 ),
	CMD_ELSE,
		WALK_NEAR( 176 ),
		CMD_SUB( 16 ),
		CMD_SUB( 6 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* Vice (fighter 26): the computer's play, its answers to what the opponent does (em_eye_ck). A
   part of EM1A_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em26_answer_tbl  a script for each answer, by its number (eye_reset)
   em26_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em26_answer_tbl[];
extern const Uint16 em26_answer_00[], em26_answer_01[], em26_answer_02[], em26_answer_03[];

const Uint16 *const em26_answer_tbl[] = {
	em26_answer_00, em26_answer_01, em26_answer_02, em26_answer_03,
};

/* answer 0 */
const Uint16 em26_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ROLL,
		CMD_THROW( 0x0100 ),
		ANSWER_WAIT,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x2500 ),
			ANSWER_WAIT,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				ATCK_REQ( 0x0100 ),
				ATCK_REQ( 0x0500 ),
				CMD_SUPER( 0x1030 ),
				CMD_ATCK( 0x4000 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x0500 ),
					ANSWER_WAIT,
				CMD_ELSE,
					CMD_SPECIAL( 0x0800 ),
					ONE_WAIT,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em26_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_NEAR( 16 ) ),
				ONE_WAIT,
				CMD_SPECIAL( 0x2800 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2800 ),
				CMD_ELSE,
					CMD_GUARD,
					ONE_WAIT,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x2800 ),
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 112 ) ),
			EM_HIGH_WAIT( 16 ),
			CMD_SPECIAL( 0x2800 ),
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_LEVEL_GE( 20 ) ),
					ANSWER_WAIT,
					CMD_ATCK( 0x2000 ),
				CMD_ELSE,
					ANSWER_WAIT,
					CMD_ATCK( 0x4100 ),
				CMD_ENDIF,
			CMD_ELSE,
				ONE_WAIT,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x4500 ),
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em26_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	WALK_NEAR( 160 ),
	GUARD_WAIT,
	CMD_JUMP( 0x4600, 0x0102, 36 ),
	ANSWER_WAIT,
	CMD_ATCK( 0x4000 ),
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em26_answer_03[] = {
	RC_RESTART,
	WALK_F_TIME( 16 ),
	GO_TAIKI,
};

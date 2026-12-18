/* Mai Shiranui (fighter 20): the computer's play, its answers to what the opponent does
   (em_eye_ck). A part of EM14_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em20_answer_tbl  a script for each answer, by its number (eye_reset)
   em20_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em20_answer_tbl[];
extern const Uint16 em20_answer_00[], em20_answer_01[], em20_answer_02[], em20_answer_03[];

const Uint16 *const em20_answer_tbl[] = {
	em20_answer_00, em20_answer_01, em20_answer_02, em20_answer_03,
};

/* answer 0 */
const Uint16 em20_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ROLL,
		COUNT_WAIT,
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
				CMD_SUPER( 0x1050 ),
				COUNT_WAIT,
				CMD_ATCK( 0x4000 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x0500 ),
					ANSWER_WAIT,
				CMD_ELSE,
					CMD_SPECIAL( 0x2800 ),
					ONE_WAIT,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em20_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_NEAR( 16 ) ),
				ONE_WAIT,
				CMD_SPECIAL( 0x2820 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2840 ),
				CMD_ELSE,
					CMD_GUARD,
					ONE_WAIT,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x2820 ),
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 112 ) ),
			EM_HIGH_WAIT( 16 ),
			CMD_SPECIAL( 0x2840 ),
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
const Uint16 em20_answer_02[] = {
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
const Uint16 em20_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_FAR( 144 ) ),
		WALK_NEAR( 144 ),
	CMD_ELSE,
		WALK_FAR( 144 ),
	CMD_ENDIF,
	GUARD_WAIT,
	CMD_JUMP( 0x4600, 0x0102, 36 ),
	ANSWER_WAIT,
	CMD_IF( IS_LEVEL_GE( 20 ) ),
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x0100 ),
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x5050 ),
			CMD_ELSE,
				CMD_IF( IS_GAUGE( 96 ) ),
					CMD_SUPER( 0x3050 ),
				CMD_ELSE,
					CMD_IF( IS_GAUGE( 48 ) ),
						CMD_SUPER( 0x1050 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2840 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x2820 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x4400 ),
			CMD_SPECIAL( 0x2840 ),
		CMD_ELSE,
			ATCK_REQ( 0x2000 ),
			CMD_SPECIAL( 0x2800 ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI, CMD_FILL,
};

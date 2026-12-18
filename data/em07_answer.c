/* Blanka (fighter 07): the computer's play, its answers to what the opponent does (em_eye_ck).
   A part of EM07_DAT.BIN on the Dreamcast; PL_ADRS's bin_eme points here.

   em07_answer_tbl  a script for each answer, by its number (eye_reset)
   em07_answer_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                    (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                    CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em07_answer_tbl[];
extern const Uint16 em07_answer_00[], em07_answer_01[], em07_answer_02[], em07_answer_03[];

const Uint16 *const em07_answer_tbl[] = {
	em07_answer_00, em07_answer_01, em07_answer_02, em07_answer_03,
	em07_answer_00, em07_answer_00, em07_answer_00, em07_answer_00,
};

/* answer 0, answer 4, answer 5, answer 6, answer 7 */
const Uint16 em07_answer_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_GAUGE( 144 ) ),
		CMD_ATCK( 0x2100 ),
		CMD_ATCK( 0x2500 ),
		ATCK_REQ( 0x4100 ),
		CMD_SPECIAL( 0x4800 ),
		CMD_SPECIAL( 0x4810 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0880 ),
		WALK_NEAR( 48 ),
		CMD_THROW( 0x0000 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI, CMD_FILL,
};

/* answer 1 */
const Uint16 em07_answer_01[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x0890 ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4810 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x4830 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			ANSWER_WAIT,
			CMD_IF( IS_NEAR( 32 ) ),
				CMD_ATCK( 0x0000 ),
				CMD_SPECIAL( 0x0850 ),
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				ANSWER_WAIT,
				CMD_ATCK( 0x4104 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x0890 ),
				CMD_SPECIAL( 0x4810 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI, CMD_FILL,
};

/* answer 2 */
const Uint16 em07_answer_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 160 ) ),
		WALK_DIST( 144 ),
		CMD_SUB( 8 ),
		ANSWER_WAIT,
		ATCK_REQ( 0x2004 ),
		CMD_SPECIAL( 0x4800 ),
	CMD_ELSE,
		CMD_WAIT( 1 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

/* answer 3 */
const Uint16 em07_answer_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 160 ) ),
		CMD_SUB( 4 ),
		WALK_DIST( 144 ),
		ANSWER_WAIT,
		GUARD_WAIT,
		ANSWER_WAIT,
		CMD_SUB( 11 ),
		ANSWER_WAIT,
		CMD_IF( IS_RANDOM ),
			ATCK_REQ( 0x2500 ),
			CMD_SPECIAL( 0x4800 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			ATCK_REQ( 0x2500 ),
			CMD_SPECIAL( 0x0880 ),
			ANSWER_WAIT,
			CMD_SPECIAL( 0x0830 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUPER( 0x5040 ),
		CMD_ELSE,
			WALK_DIST( 48 ),
			ANSWER_WAIT,
			GUARD_WAIT,
			ANSWER_WAIT,
			CMD_THROW( 0x0000 ),
			CMD_SUB( 4 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_SUB( 2 ),
	ANSWER_WAIT,
	GO_TAIKI,
};

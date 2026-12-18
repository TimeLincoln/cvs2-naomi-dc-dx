/* Morrigan (fighter 14): the computer's play, its first scripts, what it does standing by. A part
   of EM0E_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em14_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em14_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em14_taiki_tbl[];
extern const Uint16 em14_taiki_00[], em14_taiki_01[], em14_taiki_02[], em14_taiki_03[];

const Uint16 *const em14_taiki_tbl[] = {
	em14_taiki_00, em14_taiki_01, em14_taiki_02, em14_taiki_03,
};

/* rank 0 */
const Uint16 em14_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 224 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 176 ),
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_GROOVE( 3 ) ),
			CMD_CHARGE( 130 ),
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 28 ) ),
				CMD_SPECIAL( 0x08a0 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 12 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_TAIKI,
};

/* rank 1 */
const Uint16 em14_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST( 112 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 12 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* rank 2 */
const Uint16 em14_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 12 ),
	CMD_ENDIF,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	GO_TAIKI, CMD_FILL,
};

/* rank 3 */
const Uint16 em14_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_SUB( 3 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 80 ),
	CMD_IF( IS_TBL ),
		CMD_SUB( 12 ),
	CMD_ENDIF,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_ROLL,
	GO_TAIKI, CMD_FILL,
};

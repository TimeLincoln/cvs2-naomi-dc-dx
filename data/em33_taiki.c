/* Dan (fighter 33): the computer's play, its first scripts, what it does standing by. A part of
   EM21_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em33_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em33_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em33_taiki_tbl[];
extern const Uint16 em33_taiki_00[], em33_taiki_01[], em33_taiki_02[], em33_taiki_03[];

const Uint16 *const em33_taiki_tbl[] = {
	em33_taiki_00, em33_taiki_01, em33_taiki_02, em33_taiki_03,
};

/* rank 0 */
const Uint16 em33_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		CMD_SUB( 19 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 1 */
const Uint16 em33_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		CMD_SUB( 19 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em33_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 19 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* rank 3 */
const Uint16 em33_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 19 ),
	CMD_ENDIF,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK,
};

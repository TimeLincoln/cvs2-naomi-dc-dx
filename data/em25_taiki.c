/* Rugal (fighter 25): the computer's play, its first scripts, what it does standing by. A part of
   EM19_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em25_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em25_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em25_taiki_tbl[];
extern const Uint16 em25_taiki_00[], em25_taiki_01[], em25_taiki_02[], em25_taiki_03[];

const Uint16 *const em25_taiki_tbl[] = {
	em25_taiki_00, em25_taiki_01, em25_taiki_02, em25_taiki_03,
};

/* rank 0 */
const Uint16 em25_taiki_00[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	WALK_DIST( 224 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		ANSWER_WAIT,
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 1 */
const Uint16 em25_taiki_01[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 224 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		ANSWER_WAIT,
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em25_taiki_02[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		ANSWER_WAIT,
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 3 */
const Uint16 em25_taiki_03[] = {
	RC_GO_ON,
	CMD_WAIT( 8 ),
	SCRIPT_1,
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1,
	CMD_IF( IS_TBL ),
		ANSWER_WAIT,
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK,
};

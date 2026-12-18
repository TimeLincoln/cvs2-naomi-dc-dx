/* Terry Bogard (fighter 18): the computer's play, its first scripts, what it does standing by. A
   part of EM12_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em18_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em18_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em18_taiki_tbl[];
extern const Uint16 em18_taiki_00[], em18_taiki_01[], em18_taiki_02[], em18_taiki_03[];

const Uint16 *const em18_taiki_tbl[] = {
	em18_taiki_00, em18_taiki_01, em18_taiki_02, em18_taiki_03,
};

/* rank 0 */
const Uint16 em18_taiki_00[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST( 128 ),
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 1 */
const Uint16 em18_taiki_01[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	SCRIPT_1,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 2 */
const Uint16 em18_taiki_02[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	SCRIPT_1,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 3 */
const Uint16 em18_taiki_03[] = {
	RC_GO_ON,
	ANSWER_WAIT,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	GO_ATCK,
};

/* Zangief (fighter 04): the computer's play, its first scripts, what it does standing by. A part of
   EM04_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em04_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em04_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em04_taiki_tbl[];
extern const Uint16 em04_taiki_00[], em04_taiki_01[], em04_taiki_02[], em04_taiki_03[];

const Uint16 *const em04_taiki_tbl[] = {
	em04_taiki_00, em04_taiki_01, em04_taiki_02, em04_taiki_03,
};

/* rank 0 */
const Uint16 em04_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 200 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 128, 200 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 200 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 1 */
const Uint16 em04_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST_TIME( 80, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 96, 200 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 144, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 128, 200 ),
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em04_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 192, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 200 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 176, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em04_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 88, 200 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	GO_ATCK,
};

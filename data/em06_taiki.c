/* E. Honda (fighter 06): the computer's play, its first scripts, what it does standing by. A part
   of EM06_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em06_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em06_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em06_taiki_tbl[];
extern const Uint16 em06_taiki_00[], em06_taiki_01[], em06_taiki_02[], em06_taiki_03[];

const Uint16 *const em06_taiki_tbl[] = {
	em06_taiki_00, em06_taiki_01, em06_taiki_02, em06_taiki_03,
};

/* rank 0 */
const Uint16 em06_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 32, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 176, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 48, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 176, 60 ),
	WALK_DIST_TIME( 160, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 1 */
const Uint16 em06_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST_TIME( 128, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 144, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 144, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 128, 60 ),
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em06_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 112, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em06_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 80, 60 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 32, 60 ),
	ANSWER_WAIT,
	GO_ATCK,
};

/* Chun Li (fighter 02): the computer's play, its first scripts, what it does standing by. A part of
   EM02_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em02_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em02_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em02_taiki_tbl[];
extern const Uint16 em02_taiki_00[], em02_taiki_01[], em02_taiki_02[], em02_taiki_03[];

const Uint16 *const em02_taiki_tbl[] = {
	em02_taiki_00, em02_taiki_01, em02_taiki_02, em02_taiki_03,
};

/* rank 0 */
const Uint16 em02_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 48 ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 128, 48 ),
	WALK_DIST_TIME( 64, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 1 */
const Uint16 em02_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 64 ),
	WALK_DIST_TIME( 64, 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 80, 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 80, 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 192, 64 ),
	WALK_DIST_TIME( 64, 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 2 */
const Uint16 em02_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 208, 80 ),
	WALK_DIST_TIME( 64, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 96, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 80, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 208, 80 ),
	WALK_DIST_TIME( 80, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em02_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 96 ),
	WALK_DIST_TIME( 48, 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 64, 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 80, 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST_TIME( 160, 96 ),
	WALK_DIST_TIME( 96, 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 11 ),
	CMD_ENDIF,
	GO_ATCK,
};

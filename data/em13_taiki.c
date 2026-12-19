/* Akuma (fighter 13): the computer's play, its first scripts, what it does standing by. A part of
   EM0D_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em13_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em13_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em13_taiki_tbl[];
extern const Uint16 em13_taiki_00[], em13_taiki_01[], em13_taiki_02[], em13_taiki_03[];

const Uint16 *const em13_taiki_tbl[] = {
	em13_taiki_00, em13_taiki_01, em13_taiki_02, em13_taiki_03,
};

/* rank 0 */
const Uint16 em13_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_F_TIME( 32 ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_B_TIME( 8 ),
	SCRIPT_1_RANDOM,
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x2880 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 25 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 1 */
const Uint16 em13_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_FAR( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_F_TIME( 24 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x2880 ),
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 25 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em13_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_FAR( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_F_TIME( 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x0880 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_B_TIME( 16 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 25 ),
		CMD_ELSE,
			SCRIPT_1,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 3 */
const Uint16 em13_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x2880 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_F_TIME( 24 ),
	CMD_SPECIAL( 0x2881 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_B_TIME( 24 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 25 ),
		CMD_ELSE,
			SCRIPT_1,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

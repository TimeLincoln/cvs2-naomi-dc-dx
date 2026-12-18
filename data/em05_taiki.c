/* Dhalsim (fighter 05): the computer's play, its first scripts, what it does standing by. A part of
   EM05_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em05_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em05_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em05_taiki_tbl[];
extern const Uint16 em05_taiki_00[], em05_taiki_01[], em05_taiki_02[], em05_taiki_03[];

const Uint16 *const em05_taiki_tbl[] = {
	em05_taiki_00, em05_taiki_01, em05_taiki_02, em05_taiki_03,
};

/* rank 0 */
const Uint16 em05_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_FAR_TIME( 192, 60 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_B_TIME( 32 ),
	CMD_WAIT( 30 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x0870 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 1 */
const Uint16 em05_taiki_01[] = {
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
	CMD_SPECIAL( 0x2870 ),
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em05_taiki_02[] = {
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
	CMD_SPECIAL( 0x0870 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	WALK_B_TIME( 16 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em05_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_SPECIAL( 0x2870 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_F_TIME( 24 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	SCRIPT_1_RANDOM,
	WALK_B_TIME( 24 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK, CMD_FILL,
};

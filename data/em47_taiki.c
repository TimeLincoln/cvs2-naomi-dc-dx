/* Rolento (fighter 47): the computer's play, its first scripts, what it does standing by. A part of
   EM2F_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em47_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em47_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em47_taiki_tbl[];
extern const Uint16 em47_taiki_00[], em47_taiki_01[], em47_taiki_02[], em47_taiki_03[];

const Uint16 *const em47_taiki_tbl[] = {
	em47_taiki_00, em47_taiki_01, em47_taiki_02, em47_taiki_03,
};

/* rank 0 */
const Uint16 em47_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_NEAR_TIME( 256, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_NEAR_TIME( 256, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	ANSWER_WAIT,
	WALK_NEAR_TIME( 192, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_NEAR_TIME( 128, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* rank 1 */
const Uint16 em47_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	CMD_JUMP_1( 0x0000, 0x0100, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_NEAR_TIME( 192, 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_SUB( 4 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em47_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	CMD_WAIT( 16 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_F_TIME( 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1_RANDOM,
	CMD_ENDIF,
	WALK_B_TIME( 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_F_TIME( 64 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_B_TIME( 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em47_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_NEAR_TIME( 96, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_NEAR_TIME( 192, 32 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		SCRIPT_1,
	CMD_ENDIF,
	WALK_NEAR_TIME( 128, 48 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_NEAR_TIME( 256, 56 ),
	ANSWER_WAIT,
	CMD_IF( IS_TBL ),
		SCRIPT_1,
	CMD_ENDIF,
	GO_ATCK,
};

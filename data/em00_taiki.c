/* Ryu (fighter 00): the computer's play, its first scripts, what it does standing by. A part of
   EM00_DAT.BIN on the Dreamcast; PL_ADRS's bin_emt points here.

   em00_taiki_tbl  a script for each of its ranks of play (em_level; taiki_reset)
   em00_taiki_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                   (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                   CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em00_taiki_tbl[];
extern const Uint16 em00_taiki_00[], em00_taiki_01[], em00_taiki_02[], em00_taiki_03[];

const Uint16 *const em00_taiki_tbl[] = {
	em00_taiki_00, em00_taiki_01, em00_taiki_02, em00_taiki_03,
};

/* rank 0 */
const Uint16 em00_taiki_00[] = {
	RC_GO_ON,
	ANSWER_ON( 20, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	WALK_DIST( 176 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	WALK_DIST( 176 ),
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* rank 1 */
const Uint16 em00_taiki_01[] = {
	RC_GO_ON,
	ANSWER_ON( 18, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 160 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	WALK_DIST( 144 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 144 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	GO_ATCK, CMD_FILL,
};

/* rank 2 */
const Uint16 em00_taiki_02[] = {
	RC_GO_ON,
	ANSWER_ON( 16, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 128 ),
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	WALK_DIST( 112 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 112 ),
	ANSWER_WAIT,
	WALK_DIST( 80 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	GO_ATCK,
};

/* rank 3 */
const Uint16 em00_taiki_03[] = {
	RC_GO_ON,
	ANSWER_ON( 14, 0xffff ),
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	WALK_DIST( 96 ),
	ANSWER_WAIT,
	SCRIPT_1_RANDOM,
	CMD_IF( IS_TBL ),
		CMD_SUB( 27 ),
	CMD_ENDIF,
	SCRIPT_1_RANDOM,
	ANSWER_WAIT,
	WALK_DIST( 192 ),
	ANSWER_WAIT,
	WALK_DIST( 64 ),
	ANSWER_WAIT,
	GO_ATCK,
};

/* Ken (fighter 01): the computer's play, its second scripts, attacking. A part of EM01_DAT.BIN on
   the Dreamcast; PL_ADRS's bin_ema points here.

   em01_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em01_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em01_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em01_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em01_atck_tbl[];
extern const Uint8 em01_atck_pick_00[], em01_atck_pick_01[], em01_atck_pick_02[], em01_atck_pick_03[];
extern const Uint16 *const em01_atck_pick_00_sc[], *const em01_atck_pick_01_sc[],
	*const em01_atck_pick_02_sc[], *const em01_atck_pick_03_sc[];
extern const Uint16 em01_atck_00[], em01_atck_01[], em01_atck_02[], em01_atck_03[], em01_atck_04[],
	em01_atck_05[], em01_atck_06[], em01_atck_07[], em01_atck_08[], em01_atck_09[], em01_atck_10[],
	em01_atck_11[], em01_atck_12[], em01_atck_13[], em01_atck_14[], em01_atck_15[], em01_atck_16[];

const Uint8 *const em01_atck_tbl[] = {
	em01_atck_pick_00, em01_atck_pick_01, em01_atck_pick_02, em01_atck_pick_03,
};

/* rank 0 */
const Uint8 em01_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
};

const Uint16 *const em01_atck_pick_00_sc[] = {
	em01_atck_00, em01_atck_01, em01_atck_02, em01_atck_03,
	em01_atck_16,
};

const Uint16 em01_atck_00[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0200, 0x0102, 20 ),
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0800 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4800 ),
	CMD_SUB( 1 ),
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em01_atck_01[] = {
	RC_RESTART,
	CMD_JUMP( 0x4600, 0xff02, 20 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4810 ),
	WALK_NEAR_TIME( 128, 30 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4200, 0x0102, 26 ),
	COUNT_WAIT,
	ATCK_REQ( 0x0000 ),
	CMD_SPECIAL( 0x4820 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4800 ),
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em01_atck_02[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 13 ),
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0000 ),
	CMD_ATCK( 0x0000 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_SPECIAL( 0x2800 ),
		CMD_SUB( 1 ),
		CMD_SUB( 14 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0810 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_03[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0200, 0x0102, 20 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ELSE,
		CMD_SUB( 2 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x0800 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x2800 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x4800 ),
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 1 ),
		CMD_ENDIF,
		COUNT_WAIT,
	CMD_ENDIF,
	CMD_SUB( 13 ),
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 13 ),
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0400 ),
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4600, 0xff02, 1 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0820 ),
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

/* rank 1 */
const Uint8 em01_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  0,  4,  4,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
};

const Uint16 *const em01_atck_pick_01_sc[] = {
	em01_atck_04, em01_atck_05, em01_atck_06, em01_atck_07,
	em01_atck_16,
};

const Uint16 em01_atck_04[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_SPECIAL( 0x0800 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x2800 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4800 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	WALK_NEAR_TIME( 48, 40 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2404 ),
	GO_RANDOM,
};

const Uint16 em01_atck_05[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	CMD_SUB( 2 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	ATCK_REQ( 0x4100 ),
	CMD_SPECIAL( 0x4820 ),
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_06[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_SPECIAL( 0x2800 ),
	CMD_SUB( 1 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	CMD_SUB( 2 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0820 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0400 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SUPER( 0x5040 ),
	CMD_SUB( 1 ),
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_07[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 12 ),
	CMD_ATCK( 0x0000 ),
	CMD_ATCK( 0x0000 ),
	CMD_SUB( 12 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4100 ),
	CMD_SUPER( 0x1050 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_SUPER( 0x1050 ),
	CMD_SUB( 1 ),
	CMD_SUB( 14 ),
	GO_RANDOM, CMD_FILL,
};

/* rank 2 */
const Uint8 em01_atck_pick_02[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  0,  4,  4,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
};

const Uint16 *const em01_atck_pick_02_sc[] = {
	em01_atck_08, em01_atck_09, em01_atck_10, em01_atck_11,
	em01_atck_16,
};

const Uint16 em01_atck_08[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_ATCK( 0x0000 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	CMD_ATCK( 0x4400 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	CMD_ATCK( 0x4400 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	CMD_SUB( 2 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2404 ),
	GO_RANDOM,
};

const Uint16 em01_atck_09[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	WALK_NEAR_TIME( 48, 10 ),
	CMD_ATCK( 0x0000 ),
	CMD_ATCK( 0x0000 ),
	CMD_ATCK( 0x4000 ),
	COUNT_WAIT,
	WALK_NEAR_TIME( 48, 10 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4600, 0x0002, 20 ),
	COUNT_WAIT,
	WALK_NEAR_TIME( 48, 10 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0500 ),
	CMD_SPECIAL( 0x4860 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0500 ),
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em01_atck_10[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0810 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0810 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SUB( 2 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4400 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4400 ),
	CMD_ELSE,
		CMD_SUB( 2 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4200, 0x0002, 1 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x2860 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0820 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em01_atck_11[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_SPECIAL( 0x0800 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x2800 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0820 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0820 ),
	COUNT_WAIT,
	CMD_SUPER( 0x3050 ),
	CMD_SUB( 1 ),
	CMD_SUB( 14 ),
	COUNT_WAIT,
	GO_RANDOM,
};

/* rank 3 */
const Uint8 em01_atck_pick_03[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  0,  1,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em01_atck_pick_03_sc[] = {
	em01_atck_12, em01_atck_13, em01_atck_14, em01_atck_15,
};

const Uint16 em01_atck_12[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4404 ),
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_13[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4400 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4400 ),
	CMD_ELSE,
		CMD_SUB( 2 ),
	CMD_ENDIF,
	COUNT_WAIT,
	WALK_NEAR_TIME( 48, 40 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	ATCK_REQ( 0x0500 ),
	CMD_ATCK( 0x0000 ),
	CMD_ATCK( 0x4504 ),
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_14[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_SUB( 0 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	COUNT_WAIT,
	ATCK_REQ( 0x0000 ),
	CMD_SPECIAL( 0x4820 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_SUB( 10 ),
		CMD_SUB( 1 ),
		CMD_SUB( 14 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4810 ),
	CMD_ENDIF,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x4860 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_IF( IS_GAUGE( 144 ) ),
			CMD_SUPER( 0x5040 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				ATCK_REQ( 0x0100 ),
				ATCK_REQ( 0x0400 ),
				CMD_SUPER( 0x5050 ),
				CMD_SUB( 1 ),
				CMD_SUB( 14 ),
			CMD_ELSE,
				CMD_ATCK( 0x4100 ),
				CMD_SPECIAL( 0x0810 ),
				CMD_ATCK( 0x4400 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x0820 ),
		COUNT_WAIT,
		CMD_SPECIAL( 0x4810 ),
	CMD_ENDIF,
	COUNT_WAIT,
	GO_RANDOM, CMD_FILL,
};

const Uint16 em01_atck_15[] = {
	RC_RESTART,
	COUNT_WAIT,
	WALK_FAR( 128 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4600, 0x0102, 26 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0400 ),
	COUNT_WAIT,
	CMD_SUB( 2 ),
	COUNT_WAIT,
	CMD_SUB( 13 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0400 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4400 ),
	COUNT_WAIT,
	CMD_SPECIAL( 0x0860 ),
	COUNT_WAIT,
	CMD_SUPER( 0x5040 ),
	CMD_SUB( 1 ),
	CMD_SUB( 14 ),
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em01_atck_16[] = {
	RC_RESTART,
	CMD_SUB( 3 ),
	CMD_SUB( 14 ),
	GO_ATCK,
};

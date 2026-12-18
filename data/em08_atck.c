/* Vega (the claw) (fighter 08): the computer's play, its second scripts, attacking. A part of
   EM08_DAT.BIN on the Dreamcast; PL_ADRS's bin_ema points here.

   em08_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em08_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em08_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em08_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em08_atck_tbl[];
extern const Uint8 em08_atck_pick_00[], em08_atck_pick_01[], em08_atck_pick_02[], em08_atck_pick_03[];
extern const Uint16 *const em08_atck_pick_00_sc[], *const em08_atck_pick_01_sc[],
	*const em08_atck_pick_02_sc[], *const em08_atck_pick_03_sc[];
extern const Uint16 em08_atck_00[], em08_atck_01[], em08_atck_02[], em08_atck_03[], em08_atck_04[],
	em08_atck_05[], em08_atck_06[], em08_atck_07[], em08_atck_08[], em08_atck_09[], em08_atck_10[],
	em08_atck_11[], em08_atck_12[];

const Uint8 *const em08_atck_tbl[] = {
	em08_atck_pick_00, em08_atck_pick_01, em08_atck_pick_02, em08_atck_pick_03,
};

/* rank 0 */
const Uint8 em08_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
};

const Uint16 *const em08_atck_pick_00_sc[] = {
	em08_atck_00, em08_atck_01, em08_atck_02, em08_atck_12,
};

const Uint16 em08_atck_00[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x4200, 0x0102, 28 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_ATCK( 0x2100 ),
		COUNT_WAIT,
		CMD_ATCK( 0x2400 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x2500 ),
	COUNT_WAIT,
	CMD_IF( IS_FAR( 128 ) ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x0810 ),
	CMD_ATCK( 0x0100 ),
	CMD_ATCK( 0x2000 ),
	CMD_ATCK( 0x4000 ),
	GO_TAIKI, CMD_FILL,
};

const Uint16 em08_atck_01[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4600, 0x0102, 28 ),
		COUNT_WAIT,
		CMD_JUMP( 0x4600, 0xff02, 40 ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_JUMP( 0x4200, 0x0102, 28 ),
		CMD_ELSE,
			COUNT_WAIT,
			CMD_ATCK( 0x4500 ),
		CMD_ENDIF,
	CMD_ELSE,
		COUNT_WAIT,
		CMD_ATCK( 0x4500 ),
		COUNT_WAIT,
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em08_atck_02[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2820 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4600, 0xff02, 20 ),
		CMD_JUMP( 0x4600, 0xff02, 20 ),
		CMD_JUMP( 0x4200, 0x0181, 72 ),
	CMD_ELSE,
		COUNT_WAIT,
		CMD_ATCK( 0x0100 ),
		COUNT_WAIT,
		CMD_ATCK( 0x2100 ),
		CMD_SPECIAL( 0x4820 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* rank 1 */
const Uint8 em08_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
};

const Uint16 *const em08_atck_pick_01_sc[] = {
	em08_atck_03, em08_atck_04, em08_atck_05, em08_atck_12,
};

const Uint16 em08_atck_03[] = {
	RC_RESTART,
	CMD_JUMP( 0x4200, 0x0181, 72 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2500 ),
	COUNT_WAIT,
	CMD_IF( IS_FAR( 128 ) ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x0100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4000 ),
	CMD_IF( IS_FAR( 160 ) ),
		CMD_JUMP( 0x4600, 0x0102, 28 ),
	CMD_ENDIF,
	CMD_ATCK( 0x0400 ),
	WALK_NEAR( 96 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2400 ),
	WALK_NEAR( 112 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4000 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2600, 0x0001, 104 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em08_atck_04[] = {
	RC_RESTART,
	CMD_ATCK( 0x2400 ),
	CMD_ATCK( 0x0100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 120 ) ),
		CMD_JUMP( 0x4600, 0xff02, 40 ),
		COUNT_WAIT,
		CMD_ATCK( 0x0500 ),
		CMD_SPECIAL( 0x0810 ),
		CMD_ATCK( 0x2400 ),
		CMD_ATCK( 0x4400 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em08_atck_05[] = {
	RC_RESTART,
	CMD_ATCK( 0x4000 ),
	CMD_ATCK( 0x2000 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	CMD_IF( IS_FAR( 128 ) ),
		CMD_ATCK( 0x4500 ),
		COUNT_WAIT,
		CMD_ATCK( 0x0100 ),
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SPECIAL( 0x4820 ),
	COUNT_WAIT,
	CMD_ATCK( 0x0100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4600, 0xff02, 18 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4820 ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_SUPER( 0x5060 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

/* rank 2 */
const Uint8 em08_atck_pick_02[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  0,  0,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
};

const Uint16 *const em08_atck_pick_02_sc[] = {
	em08_atck_06, em08_atck_07, em08_atck_08, em08_atck_12,
};

const Uint16 em08_atck_06[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_ATCK( 0x0500 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2500 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4400 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2850 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4820 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x0100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2100 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4000 ),
	GO_TAIKI, CMD_FILL,
};

const Uint16 em08_atck_07[] = {
	RC_RESTART,
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	CMD_JUMP( 0x4200, 0x0181, 72 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2830 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2840 ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_SUPER( 0x5060 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0820 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x4820 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em08_atck_08[] = {
	RC_RESTART,
	CMD_JUMP( 0x4600, 0x0102, 28 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_THROW( 0x0000 ),
		CMD_ELSE,
			COUNT_WAIT,
			CMD_ATCK( 0x2000 ),
			COUNT_WAIT,
			CMD_ATCK( 0x4000 ),
			COUNT_WAIT,
			CMD_ATCK( 0x4400 ),
		CMD_ENDIF,
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x2500 ),
	COUNT_WAIT,
	CMD_IF( IS_FAR( 128 ) ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x4810 ),
	COUNT_WAIT,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x0810 ),
	GO_TAIKI, CMD_FILL,
};

/* rank 3 */
const Uint8 em08_atck_pick_03[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  3,  3,  0,  0,  0,  0,  1,  1,  1,  1,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  3,  3,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
};

const Uint16 *const em08_atck_pick_03_sc[] = {
	em08_atck_09, em08_atck_10, em08_atck_11, em08_atck_12,
};

const Uint16 em08_atck_09[] = {
	RC_RESTART,
	CMD_IF( IS_FAR( 160 ) ),
		CMD_JUMP( 0x4600, 0x0102, 28 ),
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 96 ) ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			WALK_NEAR( 40 ),
			CMD_THROW( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x0400 ),
			WALK_NEAR( 96 ),
			COUNT_WAIT,
			CMD_ATCK( 0x2400 ),
		CMD_ENDIF,
	CMD_ENDIF,
	WALK_NEAR( 112 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4000 ),
	COUNT_WAIT,
	CMD_ATCK( 0x2404 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_THROW( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
			COUNT_WAIT,
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em08_atck_10[] = {
	RC_RESTART,
	CMD_JUMP( 0x4600, 0xff02, 28 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x0840 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4810 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x4500 ),
	CMD_JUMP( 0x4200, 0x0181, 72 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x2810 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x4840 ),
		CMD_IF( IS_RANDOM ),
			COUNT_WAIT,
			CMD_SUPER( 0x5060 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0810 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x4820 ),
	CMD_ENDIF,
	CMD_ATCK( 0x2404 ),
	GO_TAIKI,
};

const Uint16 em08_atck_11[] = {
	RC_RESTART,
	WALK_NEAR_TIME( 128, 20 ),
	CMD_IF( IS_EM_AIR ),
		JUMP_CATCH( 0x0101, 0x0101, 24 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x0100 ),
	CMD_ATCK( 0x2500 ),
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_THROW( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x4500 ),
			CMD_SUPER( 0x5090 ),
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 80 ) ),
		WALK_NEAR_TIME( 48, 20 ),
		CMD_THROW( 0x0000 ),
		COUNT_WAIT,
		CMD_ATCK( 0x2000 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_ATCK( 0x2500 ),
	COUNT_WAIT,
	CMD_IF( IS_FAR( 128 ) ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x4820 ),
	COUNT_WAIT,
	ATCK_REQ( 0x2500 ),
	CMD_SPECIAL( 0x2810 ),
	GO_TAIKI,
};

const Uint16 em08_atck_12[] = {
	RC_RESTART,
	CMD_SUB( 9 ),
	CMD_SUB( 14 ),
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x2004 ),
	CMD_ELSE,
		CMD_ATCK( 0x4004 ),
	CMD_ENDIF,
	GO_TAIKI,
};

/* Hibiki (fighter 42): the computer's play, its second scripts, attacking. A part of EM2A_DAT.BIN
   on the Dreamcast; PL_ADRS's bin_ema points here.

   em42_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em42_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em42_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em42_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em42_atck_tbl[];
extern const Uint8 em42_atck_pick_00[], em42_atck_pick_01[];
extern const Uint16 *const em42_atck_pick_00_sc[], *const em42_atck_pick_01_sc[];
extern const Uint16 em42_atck_00[], em42_atck_01[], em42_atck_02[], em42_atck_03[], em42_atck_04[],
	em42_atck_05[], em42_atck_06[], em42_atck_07[];

const Uint8 *const em42_atck_tbl[] = {
	em42_atck_pick_00, em42_atck_pick_00, em42_atck_pick_01, em42_atck_pick_01,
};

/* rank 0, rank 1 */
const Uint8 em42_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  4,  2,  3,  5,  6,  7,  0,  0,  4,  2,  3,  5,  6,  7,  0,
	 0,  4,  2,  3,  5,  6,  7,  0,  0,  4,  2,  3,  5,  6,  7,  0,
	/* em_pick_top 32 */
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
	/* em_pick_top 64 */
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
};

const Uint16 *const em42_atck_pick_00_sc[] = {
	em42_atck_07, em42_atck_00, em42_atck_01, em42_atck_02,
	em42_atck_03, em42_atck_04, em42_atck_05, em42_atck_06,
};

/* rank 2, rank 3 */
const Uint8 em42_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  1,  3,  4,  5,  6,  7,  0,  0,  1,  3,  4,  5,  6,  7,  0,
	 2,  1,  3,  4,  5,  6,  7,  0,  2,  1,  3,  4,  5,  6,  7,  0,
	/* em_pick_top 32 */
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
	 1,  1,  3,  4,  5,  6,  7,  2,  1,  1,  3,  4,  5,  6,  7,  2,
	/* em_pick_top 64 */
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
	 1,  1,  3,  4,  5,  6,  7,  0,  1,  1,  3,  4,  5,  6,  7,  0,
};

const Uint16 *const em42_atck_pick_01_sc[] = {
	em42_atck_07, em42_atck_00, em42_atck_01, em42_atck_02,
	em42_atck_03, em42_atck_04, em42_atck_05, em42_atck_06,
};

const Uint16 em42_atck_00[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4200, 0x0102, 32 ),
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_SUB( 5 ),
		CMD_ENDIF,
		COUNT_WAIT,
	CMD_ENDIF,
	CMD_IF( IS_LEVEL_GE( 16 ) ),
		CMD_IF( IS_GAUGE( 144 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 9 ),
			CMD_ELSE,
				CMD_SUB( 10 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUB( 8 ),
			CMD_ELSE,
				CMD_IF( IS_NEAR( 96 ) ),
					CMD_SUB( 5 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SUB( 3 ),
					CMD_ELSE,
						CMD_SUB( 4 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_SUB( 5 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 3 ),
				CMD_ELSE,
					CMD_SUB( 4 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em42_atck_01[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 128 ) ),
			CMD_SUB( 3 ),
		CMD_ENDIF,
	CMD_ENDIF,
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4200, 0x0102, 32 ),
	CMD_SUB( 12 ),
	GO_TAIKI,
};

const Uint16 em42_atck_02[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_ATCK( 0x4100 ),
		CMD_ENDIF,
	CMD_ENDIF,
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_SUB( 8 ),
	CMD_ELSE,
		CMD_SUB( 3 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em42_atck_03[] = {
	RC_RESTART,
	CMD_IF( IS_RANDOM ),
		WALK_NEAR_TIME( 48, 64 ),
		CMD_SUB( 2 ),
	CMD_ELSE,
		CMD_JUMP( 0x4200, 0x0102, 32 ),
		CMD_SUB( 2 ),
	CMD_ENDIF,
	CMD_SUB( 1 ),
	GO_TAIKI, CMD_FILL,
};

const Uint16 em42_atck_04[] = {
	RC_RESTART,
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_DIST( 128 ),
	CMD_SUB( 4 ),
	COUNT_WAIT,
	WALK_DIST( 128 ),
	CMD_SUB( 11 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_DIST( 128 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 4 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em42_atck_05[] = {
	RC_RESTART,
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_NEAR( 144 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_ROLL,
	COUNT_WAIT,
	CMD_SUB( 11 ),
	COUNT_WAIT,
	CMD_ROLL,
	COUNT_WAIT,
	CMD_SUB( 4 ),
	CMD_IF( IS_NEAR( 64 ) ),
		CMD_SUB( 5 ),
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em42_atck_06[] = {
	RC_RESTART,
	WALK_NEAR( 144 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_ROLL,
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_SUB( 4 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_NEAR( 48 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 5 ),
	CMD_ELSE,
		CMD_SUB( 2 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em42_atck_07[] = {
	RC_RESTART,
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 3 ),
	CMD_ELSE,
		CMD_SUB( 4 ),
	CMD_ENDIF,
	WALK_NEAR( 144 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4400 ),
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_SUB( 12 ),
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_SUB( 4 ),
	COUNT_WAIT,
	CMD_SUB( 3 ),
	COUNT_WAIT,
	GO_TAIKI, CMD_FILL,
};

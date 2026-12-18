/* Todoh (fighter 40): the computer's play, its second scripts, attacking. A part of EM28_DAT.BIN on
   the Dreamcast; PL_ADRS's bin_ema points here.

   em40_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em40_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em40_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em40_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em40_atck_tbl[];
extern const Uint8 em40_atck_pick_00[], em40_atck_pick_01[];
extern const Uint16 *const em40_atck_pick_00_sc[], *const em40_atck_pick_01_sc[];
extern const Uint16 em40_atck_00[], em40_atck_01[], em40_atck_02[], em40_atck_03[], em40_atck_04[],
	em40_atck_05[], em40_atck_06[], em40_atck_07[];

const Uint8 *const em40_atck_tbl[] = {
	em40_atck_pick_00, em40_atck_pick_00, em40_atck_pick_01, em40_atck_pick_01,
};

/* rank 0, rank 1 */
const Uint8 em40_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  2,  0,  0,  5,  6,  7,  7,  2,  2,  0,  3,  5,  6,  7,  6,
	 2,  2,  0,  3,  5,  6,  7,  5,  2,  2,  0,  3,  5,  6,  7,  1,
	/* em_pick_top 32 */
	 1,  1,  0,  0,  5,  6,  7,  2,  1,  1,  3,  4,  5,  6,  7,  2,
	 1,  0,  3,  4,  5,  6,  7,  2,  1,  0,  3,  4,  5,  6,  7,  0,
	/* em_pick_top 64 */
	 1,  0,  0,  0,  5,  6,  7,  1,  1,  1,  3,  4,  5,  6,  7,  2,
	 1,  1,  3,  4,  5,  6,  7,  7,  1,  1,  3,  4,  5,  6,  7,  2,
};

const Uint16 *const em40_atck_pick_00_sc[] = {
	em40_atck_00, em40_atck_01, em40_atck_02, em40_atck_03,
	em40_atck_04, em40_atck_05, em40_atck_06, em40_atck_07,
};

/* rank 2, rank 3 */
const Uint8 em40_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  5,  6,  7,  4,  1,  0,  3,  4,  5,  6,  7,  4,
	 1,  2,  3,  4,  5,  6,  7,  3,  1,  2,  3,  4,  5,  6,  7,  3,
	/* em_pick_top 32 */
	 0,  2,  0,  0,  5,  6,  7,  7,  1,  2,  3,  4,  5,  6,  7,  7,
	 1,  1,  3,  4,  5,  6,  7,  2,  1,  1,  3,  4,  5,  6,  7,  2,
	/* em_pick_top 64 */
	 0,  2,  0,  0,  5,  6,  7,  1,  1,  1,  3,  4,  5,  6,  7,  1,
	 1,  1,  3,  4,  5,  6,  7,  7,  1,  1,  3,  4,  5,  6,  7,  2,
};

const Uint16 *const em40_atck_pick_01_sc[] = {
	em40_atck_00, em40_atck_01, em40_atck_02, em40_atck_03,
	em40_atck_04, em40_atck_05, em40_atck_06, em40_atck_07,
};

const Uint16 em40_atck_00[] = {
	RC_RESTART,
	CMD_SUB( 8 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 1 ),
	CMD_ELSE,
		CMD_SUB( 8 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_IF( IS_RANDOM_4 ),
		CMD_SUB( 10 ),
	CMD_ENDIF,
	GO_ATCK,
};

const Uint16 em40_atck_01[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_ROLL,
			CMD_ELSE,
				CMD_SUB( 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 160 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 2 ),
				CMD_ELSE,
					CMD_SUB( 1 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 48 ) ),
			CMD_SUB( 3 ),
			CMD_ATCK( 0x4500 ),
		CMD_ELSE,
			CMD_IF( IS_NEAR( 128 ) ),
				CMD_ATCK( 0x4500 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 7 ),
					CMD_IF( IS_GAUGE( 48 ) ),
						CMD_SUB( 10 ),
					CMD_ELSE,
						CMD_SUB( 8 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SUB( 8 ),
					COUNT_WAIT,
					CMD_SUB( 8 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_ATCK, CMD_FILL,
};

const Uint16 em40_atck_02[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 80 ) ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 160 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 2 ),
				CMD_ELSE,
					CMD_SUB( 1 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			WALK_NEAR( 176 ),
			CMD_SUB( 7 ),
			COUNT_WAIT,
			CMD_SUB( 5 ),
		CMD_ELSE,
			CMD_SUB( 8 ),
			CMD_SUB( 5 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em40_atck_03[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_SUB( 2 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			WALK_NEAR( 176 ),
			CMD_SUB( 7 ),
			COUNT_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2000 ),
				CMD_SUB( 8 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM_4 ),
					CMD_SUB( 4 ),
				CMD_ELSE,
					CMD_SUB( 8 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SUB( 8 ),
			COUNT_WAIT,
			CMD_SUB( 8 ),
			COUNT_WAIT,
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_SUB( 5 ),
	GO_ATCK, CMD_FILL,
};

const Uint16 em40_atck_04[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 1 ),
			CMD_SUB( 9 ),
		CMD_ELSE,
			CMD_SUB( 2 ),
		CMD_ENDIF,
	CMD_ELSE,
		WALK_NEAR( 160 ),
		CMD_SUB( 7 ),
		COUNT_WAIT,
		CMD_IF( IS_RANDOM_4 ),
			CMD_SUB( 8 ),
		CMD_ELSE,
			CMD_SUB( 3 ),
			CMD_IF( IS_RANDOM ),
				CMD_SUB( 8 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em40_atck_05[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_RANDOM ),
			CMD_SUB( 1 ),
			CMD_SUB( 9 ),
		CMD_ELSE,
			CMD_SUB( 2 ),
		CMD_ENDIF,
	CMD_ENDIF,
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_SUB( 6 ),
	WALK_NEAR( 176 ),
	COUNT_WAIT,
	CMD_SUB( 7 ),
	COUNT_WAIT,
	ATCK_REQ( 0x0500 ),
	CMD_SUB( 8 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4000 ),
	COUNT_WAIT,
	CMD_SUB( 7 ),
	COUNT_WAIT,
	CMD_SUB( 5 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	GO_RANDOM,
};

const Uint16 em40_atck_06[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_SUB( 1 ),
	CMD_ENDIF,
	WALK_NEAR( 160 ),
	COUNT_WAIT,
	CMD_ATCK( 0x4400 ),
	WALK_NEAR( 128 ),
	COUNT_WAIT,
	WALK_NEAR( 176 ),
	CMD_SUB( 7 ),
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_SUB( 10 ),
	CMD_ELSE,
		CMD_SUB( 8 ),
	CMD_ENDIF,
	COUNT_WAIT,
	WALK_NEAR( 160 ),
	CMD_SUB( 5 ),
	COUNT_WAIT,
	GO_ATCK,
};

const Uint16 em40_atck_07[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_SUB( 1 ),
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		WALK_NEAR( 96 ),
		CMD_SUB( 5 ),
		COUNT_WAIT,
		WALK_NEAR( 48 ),
		CMD_SUB( 3 ),
		COUNT_WAIT,
	CMD_ENDIF,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 7 ),
	CMD_ENDIF,
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_SUB( 10 ),
	CMD_ELSE,
		CMD_SUB( 8 ),
	CMD_ENDIF,
	WALK_NEAR( 96 ),
	CMD_SUB( 8 ),
	COUNT_WAIT,
	WALK_NEAR( 96 ),
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_SUB( 5 ),
	CMD_ELSE,
		CMD_SUB( 4 ),
	CMD_ENDIF,
	GO_ATCK,
};

/* Dhalsim (fighter 05): the computer's play, its second scripts, attacking. A part of EM05_DAT.BIN
   on the Dreamcast; PL_ADRS's bin_ema points here.

   em05_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em05_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em05_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em05_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em05_atck_tbl[];
extern const Uint8 em05_atck_pick_00[], em05_atck_pick_01[], em05_atck_pick_02[], em05_atck_pick_03[];
extern const Uint16 *const em05_atck_pick_00_sc[], *const em05_atck_pick_01_sc[],
	*const em05_atck_pick_02_sc[], *const em05_atck_pick_03_sc[];
extern const Uint16 em05_atck_00[], em05_atck_01[], em05_atck_02[], em05_atck_03[], em05_atck_04[],
	em05_atck_05[], em05_atck_06[], em05_atck_07[], em05_atck_08[], em05_atck_09[], em05_atck_10[],
	em05_atck_11[], em05_atck_12[], em05_atck_13[];

const Uint8 *const em05_atck_tbl[] = {
	em05_atck_pick_00, em05_atck_pick_01, em05_atck_pick_02, em05_atck_pick_03,
};

/* rank 0 */
const Uint8 em05_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
};

const Uint16 *const em05_atck_pick_00_sc[] = {
	em05_atck_00, em05_atck_04, em05_atck_09, em05_atck_13,
};

const Uint16 em05_atck_00[] = {
	RC_RESTART,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_SPECIAL( 0x4800 ),
	GO_TAIKI,
};

/* rank 1 */
const Uint8 em05_atck_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
};

const Uint16 *const em05_atck_pick_01_sc[] = {
	em05_atck_01, em05_atck_05, em05_atck_10, em05_atck_13,
};

const Uint16 em05_atck_01[] = {
	RC_RESTART,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_SPECIAL( 0x2800 ),
	GO_TAIKI,
};

/* rank 2 */
const Uint8 em05_atck_pick_02[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
	 1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  3,  3,
};

const Uint16 *const em05_atck_pick_02_sc[] = {
	em05_atck_02, em05_atck_06, em05_atck_11, em05_atck_13,
};

const Uint16 em05_atck_02[] = {
	RC_RESTART,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_SPECIAL( 0x0800 ),
	GO_TAIKI,
};

/* rank 3 */
const Uint8 em05_atck_pick_03[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  3,  3,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  3,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  2,  2,  2,  2,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  4,  4,
};

const Uint16 *const em05_atck_pick_03_sc[] = {
	em05_atck_03, em05_atck_07, em05_atck_08, em05_atck_12,
	em05_atck_13,
};

const Uint16 em05_atck_03[] = {
	RC_RESTART,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_JUMP( 0x4202, 0x0002, 20 ),
	GO_TAIKI,
};

const Uint16 em05_atck_04[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0602, 0xff02, 20 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2602, 0x0002, 20 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4602, 0x0102, 20 ),
	GO_TAIKI, CMD_FILL,
};

const Uint16 em05_atck_05[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0602, 0xff02, 16 ),
	COUNT_WAIT,
	CMD_JUMP( 0x2602, 0x0002, 16 ),
	COUNT_WAIT,
	CMD_JUMP( 0x4602, 0x0102, 16 ),
	COUNT_WAIT,
	DIST_ATCK,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em05_atck_06[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0602, 0xff02, 12 ),
	COUNT_WAIT,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_JUMP( 0x2602, 0x0002, 12 ),
	COUNT_WAIT,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_JUMP( 0x4602, 0x0102, 12 ),
	COUNT_WAIT,
	DIST_ATCK,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em05_atck_07[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0602, 0x0102, 8 ),
	COUNT_WAIT,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_JUMP( 0x2602, 0x0102, 8 ),
	COUNT_WAIT,
	FREE_WAIT,
	CMD_JUMP( 0x4602, 0x0102, 8 ),
	COUNT_WAIT,
	CMD_IF( IS_HIT ),
		CMD_IF( IS_SHOT ),
			ATCK_REQ( 0x2508 ),
			CMD_SPECIAL( 0x4800 ),
		CMD_ELSE,
			ATCK_REQ( 0x2108 ),
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 40 ) ),
			CMD_SUB( 0 ),
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x4800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em05_atck_08[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_JUMP( 0x0602, 0x0102, 8 ),
	COUNT_WAIT,
	DIST_ATCK,
	COUNT_WAIT,
	CMD_JUMP( 0x2602, 0x0102, 8 ),
	COUNT_WAIT,
	FREE_WAIT,
	CMD_JUMP( 0x4602, 0x0102, 12 ),
	COUNT_WAIT,
	CMD_IF( IS_HIT ),
		ATCK_REQ( 0x2508 ),
		CMD_SPECIAL( 0x4800 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 40 ) ),
			CMD_SUB( 0 ),
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_SPECIAL( 0x4800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em05_atck_09[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_JUMP( 0x4202, 0x0001, 96 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_IF( IS_NEAR( 40 ) ),
				CMD_JUMP( 0x0200, 0x0002, 12 ),
			CMD_ELSE,
				CMD_JUMP( 0x0200, 0x0102, 12 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_JUMP( 0x4200, 0x0102, 12 ),
		CMD_ENDIF,
	CMD_ENDIF,
	DIST_ATCK,
	GO_TAIKI,
};

const Uint16 em05_atck_10[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_JUMP( 0x2200, 0xff02, 16 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_JUMP( 0x0200, 0x0002, 10 ),
		CMD_ELSE,
			CMD_JUMP( 0x4200, 0x0102, 10 ),
		CMD_ENDIF,
	CMD_ENDIF,
	DIST_ATCK,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em05_atck_11[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_JUMP( 0x2208, 0x0001, 80 ),
		CMD_ELSE,
			CMD_JUMP( 0x2200, 0xff02, 14 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_JUMP( 0x0200, 0x0002, 6 ),
		CMD_ELSE,
			CMD_JUMP( 0x4200, 0x0102, 6 ),
		CMD_ENDIF,
	CMD_ENDIF,
	DIST_ATCK,
	GO_TAIKI,
};

const Uint16 em05_atck_12[] = {
	RC_RESTART,
	COUNT_WAIT,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_SPECIAL( 0x4820 ),
			CMD_SUB( 1 ),
		CMD_ELSE,
			CMD_JUMP( 0x2200, 0xff02, 14 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_JUMP( 0x4208, 0xff02, 2 ),
		CMD_ELSE,
			CMD_JUMP( 0x4200, 0x0002, 2 ),
		CMD_ENDIF,
	CMD_ENDIF,
	DIST_ATCK,
	GO_TAIKI,
};

const Uint16 em05_atck_13[] = {
	RC_RESTART,
	CMD_SUB( 3 ),
	CMD_SUB( 2 ),
	GO_ATCK,
};

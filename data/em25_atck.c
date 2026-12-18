/* Rugal (fighter 25): the computer's play, its second scripts, attacking. A part of EM19_DAT.BIN on
   the Dreamcast; PL_ADRS's bin_ema points here.

   em25_atck_tbl         a picker for each of its ranks of play (em_level; atck_reset)
   em25_atck_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em25_atck_pick_NN_sc  the picker's scripts, which its numbers pick
   em25_atck_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes
   em25_atck_unused_NN   scripts that nothing reaches */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em25_atck_tbl[];
extern const Uint8 em25_atck_pick_00[];
extern const Uint16 *const em25_atck_pick_00_sc[];
extern const Uint16 em25_atck_00[], em25_atck_01[], em25_atck_02[], em25_atck_03[], em25_atck_unused_00[];

const Uint8 *const em25_atck_tbl[] = {
	em25_atck_pick_00, em25_atck_pick_00, em25_atck_pick_00, em25_atck_pick_00,
};

/* rank 0, rank 1, rank 2, rank 3 */
const Uint8 em25_atck_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
	 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em25_atck_pick_00_sc[] = {
	em25_atck_00, em25_atck_01, em25_atck_02, em25_atck_03,
	em25_atck_00, em25_atck_01, em25_atck_02, em25_atck_03,
};

const Uint16 em25_atck_00[] = {
	RC_RESTART,
	CMD_IF( IS_FAR( 224 ) ),
		CMD_SPECIAL( 0x0800 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_SUB( 3 ),
	CMD_IF( IS_FAR( 224 ) ),
		CMD_SPECIAL( 0x2800 ),
	CMD_ENDIF,
	COUNT_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_FAR( 224 ) ),
			CMD_SPECIAL( 0x0810 ),
		CMD_ELSE,
			CMD_SUB( 3 ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2840 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0810 ),
		CMD_ELSE,
			CMD_SUB( 3 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em25_atck_01[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_SUB( 3 ),
	CMD_ENDIF,
	WALK_DIST_TIME( 144, 64 ),
	CMD_SUB( 4 ),
	CMD_IF( IS_HIT_37 ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_GAUGE( 2 ) ),
				ATCK_REQ( 0x0500 ),
				CMD_SUPER( 0x1090 ),
			CMD_ELSE,
				ATCK_REQ( 0x0400 ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_CHANCE( 20 ) ),
				ATCK_REQ( 0x0500 ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ELSE,
				ATCK_REQ( 0x4400 ),
				CMD_SUB( 6 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 48 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x0830 ),
			CMD_ELSE,
				CMD_SUB( 7 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em25_atck_02[] = {
	RC_RESTART,
	CMD_SUB( 2 ),
	CMD_IF( IS_FAR( 240 ) ),
		CMD_SPECIAL( 0x2800 ),
	CMD_ENDIF,
	CMD_IF( IS_NEAR( 128 ) ),
		WALK_NEAR_TIME( 48, 64 ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP_1( 0x0600, 0x0102, 15 ),
			CMD_ELSE,
				CMD_SUB( 3 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 56 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 5 ),
				CMD_ELSE,
					CMD_JUMP_1( 0x0000, 0xff00, 0 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SUB( 7 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x2800 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em25_atck_03[] = {
	RC_RESTART,
	CMD_SUB( 2 ),
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUB( 11 ),
			CMD_ELSE,
				CMD_SUB( 10 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_FAR( 160 ) ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUB( 15 ),
				CMD_ELSE,
					CMD_SUB( 6 ),
				CMD_ENDIF,
			CMD_ELSE,
				COUNT_WAIT,
				CMD_SUB( 3 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_ROLL,
				CMD_SUB( 7 ),
			CMD_ELSE,
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUB( 11 ),
				CMD_ELSE,
					CMD_SUB( 10 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_FAR( 192 ) ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUB( 15 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SUB( 6 ),
					CMD_ELSE,
						CMD_SUB( 17 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SUB( 16 ),
				CMD_ELSE,
					CMD_JUMP( 0x0000, 0xff00, 0 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em25_atck_unused_00[] = {	/* nothing reaches it */
	RC_RESTART,
	CMD_IF( IS_EM_SHOT ),
		CMD_SPECIAL( 0x0820 ),
	CMD_ELSE,
		COUNT_WAIT,
	CMD_ENDIF,
	GO_TAIKI,
};

/* Terry Bogard (fighter 18): the computer's play, its third scripts, dodging. A part of
   EM12_DAT.BIN on the Dreamcast; PL_ADRS's bin_emy points here.

   em18_yoke_tbl         a picker for each of the opponent's frames, by its frame_act's yoke_no
                         (yoke_reset)
   em18_yoke_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em18_yoke_pick_NN_sc  the picker's scripts, which its numbers pick
   em18_yoke_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em18_yoke_tbl[];
extern const Uint8 em18_yoke_pick_00[], em18_yoke_pick_01[];
extern const Uint16 *const em18_yoke_pick_00_sc[], *const em18_yoke_pick_01_sc[];
extern const Uint16 em18_yoke_00[], em18_yoke_01[], em18_yoke_02[], em18_yoke_03[], em18_yoke_04[],
	em18_yoke_05[];

const Uint8 *const em18_yoke_tbl[] = {
	em18_yoke_pick_00, em18_yoke_pick_01, em18_yoke_pick_01,
};

/* yoke_no 0 */
const Uint8 em18_yoke_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  4,  0,  0,  0,  3,  3,  1,  1,  4,
	 1,  1,  1,  1,  1,  1,  1,  4,  1,  1,  2,  2,  2,  2,  2,  4,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  4,  4,  4,  1,  1,  1,  3,  3,  3,  4,  4,
	 1,  1,  1,  1,  1,  3,  4,  4,  2,  2,  2,  2,  2,  2,  4,  5,
	/* em_pick_top 64 */
	 0,  0,  3,  3,  3,  2,  4,  4,  1,  1,  1,  3,  4,  4,  4,  4,
	 1,  1,  1,  3,  4,  4,  4,  4,  2,  2,  2,  2,  2,  2,  5,  5,
};

const Uint16 *const em18_yoke_pick_00_sc[] = {
	em18_yoke_00, em18_yoke_01, em18_yoke_02, em18_yoke_03,
	em18_yoke_04, em18_yoke_05,
};

/* yoke_no 1, yoke_no 2 */
const Uint8 em18_yoke_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3,  1,  1,  1,  1,
	 1,  1,  1,  1,  4,  4,  4,  4,  4,  4,  5,  5,  5,  5,  5,  4,
	/* em_pick_top 32 */
	 0,  2,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  1,  1,  1,  1,
	 4,  4,  4,  4,  4,  4,  4,  4,  5,  5,  5,  5,  5,  5,  4,  4,
	/* em_pick_top 64 */
	 1,  1,  1,  1,  3,  3,  3,  3,  4,  4,  4,  4,  4,  4,  4,  4,
	 4,  4,  4,  4,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,
};

const Uint16 *const em18_yoke_pick_01_sc[] = {
	em18_yoke_00, em18_yoke_01, em18_yoke_02, em18_yoke_03,
	em18_yoke_04, em18_yoke_05,
};

const Uint16 em18_yoke_00[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_GUARD,
	ANSWER_WAIT,
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4600, 0xff01, 48 ),
	CMD_ELSE,
		ONE_WAIT,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em18_yoke_01[] = {
	RC_RESTART,
	CMD_IF( IS_EM_SHOT ),
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SUPER( 0x1050 ),
			CMD_ELSE,
				CMD_SUPER( 0x1060 ),
			CMD_ENDIF,
		CMD_ELSE,
			ANSWER_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_RANDOM ),
					CMD_JUMP_1( 0x0600, 0x0102, 20 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2800 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_RANDOM ),
						CMD_JUMP_1( 0x0200, 0x0102, 20 ),
					CMD_ELSE,
						CMD_ROLL,
						CMD_ROLL,
						CMD_THROW( 0x0100 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_SPECIAL( 0x2800 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		COUNT_WAIT,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0100 ),
			CMD_ATCK( 0x0100 ),
			CMD_ROLL,
			CMD_SPECIAL( 0x2800 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	ANSWER_WAIT,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em18_yoke_02[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_NEAR( 96 ) ),
		CMD_IF( IS_NEAR( 32 ) ),
			EM_ATCK_COPY,
			ONE_WAIT,
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ELSE,
		EM_ATCK_COPY,
		ONE_WAIT,
		WALK_NEAR( 48 ),
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em18_yoke_03[] = {
	RC_RESTART,
	CMD_IF( IS_EM_SHOT ),
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_SPECIAL( 0x2830 ),
		CMD_ELSE,
			ONE_WAIT,
			CMD_ROLL,
			CMD_THROW( 0x0100 ),
			ANSWER_WAIT,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ELSE,
		COUNT_WAIT,
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x1050 ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUPER( 0x1060 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2830 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SPECIAL( 0x2830 ),
				ANSWER_WAIT,
				CMD_SPECIAL( 0x2820 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x1060 ),
				CMD_IF( IS_GAUGE( 48 ) ),
					CMD_SUPER( 0x1060 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2810 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_SPECIAL( 0x2800 ),
				ANSWER_WAIT,
				CMD_SPECIAL( 0x2810 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em18_yoke_04[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_SPECIAL( 0x2820 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_SHOT ),
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_ROLL,
				COUNT_WAIT,
				CMD_THROW( 0x0000 ),
			CMD_ELSE,
				CMD_ROLL,
				CMD_ROLL,
				COUNT_WAIT,
				CMD_THROW( 0x0100 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x2810 ),
			CMD_ROLL,
			COUNT_WAIT,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI, CMD_FILL,
};

const Uint16 em18_yoke_05[] = {
	RC_RESTART,
	CMD_IF( IS_EM_AIR ),
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_SPECIAL( 0x2820 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_SHOT ),
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_ROLL,
				COUNT_WAIT,
				CMD_THROW( 0x0000 ),
			CMD_ELSE,
				CMD_JUMP_1( 0x0200, 0x0102, 20 ),
				ATCK_REQ( 0x0100 ),
				ATCK_REQ( 0x0500 ),
				CMD_SPECIAL( 0x2800 ),
				COUNT_WAIT,
				CMD_SPECIAL( 0x2810 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x2800 ),
			COUNT_WAIT,
			CMD_SPECIAL( 0x2830 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

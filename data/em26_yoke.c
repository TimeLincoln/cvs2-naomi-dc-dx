/* Vice (fighter 26): the computer's play, its third scripts, dodging. A part of EM1A_DAT.BIN on the
   Dreamcast; PL_ADRS's bin_emy points here.

   em26_yoke_tbl         a picker for each of the opponent's frames, by its frame_act's yoke_no
                         (yoke_reset)
   em26_yoke_pick_NN     a picker (CPU_PICK): three rows of 32 numbers, a row for each em_pick_top
                         (0, 32 or 64, by the difficulty and the round), of which one is taken at
                         random
   em26_yoke_pick_NN_sc  the picker's scripts, which its numbers pick
   em26_yoke_NN          a script, in cpu_cmd.h's commands: first what it does when the fighter gets
                         up (RC_), last the command that says what runs next (GO_, or SUB_RETURN),
                         then CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint8 *const em26_yoke_tbl[];
extern const Uint8 em26_yoke_pick_00[], em26_yoke_pick_01[], em26_yoke_pick_02[];
extern const Uint16 *const em26_yoke_pick_00_sc[], *const em26_yoke_pick_01_sc[],
	*const em26_yoke_pick_02_sc[];
extern const Uint16 em26_yoke_00[], em26_yoke_01[], em26_yoke_02[], em26_yoke_03[];

const Uint8 *const em26_yoke_tbl[] = {
	em26_yoke_pick_00, em26_yoke_pick_01, em26_yoke_pick_02,
};

/* yoke_no 0 */
const Uint8 em26_yoke_pick_00[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  0,  3,  2,  2,  2,  2,  2,  2,  2,  3,
	 1,  1,  1,  1,  1,  1,  1,  3,  0,  1,  2,  0,  1,  2,  1,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,
	 3,  3,  3,  3,  3,  3,  3,  3,  2,  2,  2,  2,  2,  2,  2,  2,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  2,  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em26_yoke_pick_00_sc[] = {
	em26_yoke_00, em26_yoke_01, em26_yoke_02, em26_yoke_03,
};

/* yoke_no 1 */
const Uint8 em26_yoke_pick_01[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  2,  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,
	 1,  1,  1,  1,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
	 3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 0,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  3,  3,  3,  3,
	 3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em26_yoke_pick_01_sc[] = {
	em26_yoke_00, em26_yoke_01, em26_yoke_02, em26_yoke_03,
};

/* yoke_no 2 */
const Uint8 em26_yoke_pick_02[] = {
	/* em_pick_top 0 */
	 0,  0,  0,  0,  0,  0,  3,  3,  2,  2,  2,  2,  2,  2,  3,  3,
	 1,  1,  1,  1,  1,  1,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 32 */
	 0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,
	 3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
	/* em_pick_top 64 */
	 0,  0,  0,  0,  1,  1,  2,  2,  1,  1,  1,  1,  3,  3,  3,  3,
	 3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
};

const Uint16 *const em26_yoke_pick_02_sc[] = {
	em26_yoke_00, em26_yoke_01, em26_yoke_02, em26_yoke_03,
};

const Uint16 em26_yoke_00[] = {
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

const Uint16 em26_yoke_01[] = {
	RC_RESTART,
	CMD_IF( IS_EM_SHOT ),
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SUPER( 0x10a0 ),
			CMD_ELSE,
				CMD_ROLL,
				CMD_SUPER( 0x10a0 ),
			CMD_ENDIF,
		CMD_ELSE,
			ANSWER_WAIT,
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_RANDOM ),
					CMD_JUMP_1( 0x0600, 0x0102, 20 ),
				CMD_ELSE,
					CMD_ROLL,
					CMD_SPECIAL( 0x2860 ),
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
					CMD_JUMP_1( 0x0200, 0x0102, 20 ),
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
			CMD_SPECIAL( 0x2850 ),
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

const Uint16 em26_yoke_02[] = {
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

const Uint16 em26_yoke_03[] = {
	RC_RESTART,
	ANSWER_WAIT,
	CMD_IF( IS_EM_SHOT ),
		CMD_ROLL,
		CMD_IF( IS_EM_SHOT ),
			CMD_ROLL,
			CMD_THROW( 0x0100 ),
		CMD_ELSE,
			CMD_ATCK( 0x2500 ),
			CMD_ATCK( 0x2500 ),
			CMD_SPECIAL( 0x2800 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_JUMP( 0x4600, 0xff01, 48 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2800 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_NEAR( 96 ) ),
				CMD_IF( IS_NEAR( 32 ) ),
					EM_ATCK_COPY,
					ONE_WAIT,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x2880 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2800 ),
						CMD_ROLL,
						CMD_SPECIAL( 0x2800 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				ONE_WAIT,
				CMD_SPECIAL( 0x2880 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	GO_TAIKI,
};

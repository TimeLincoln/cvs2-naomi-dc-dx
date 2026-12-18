/* Chun Li (fighter 02): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM02_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em02_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em02_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em02_sub_tbl[];
extern const Uint16 em02_sub_00[], em02_sub_01[], em02_sub_02[], em02_sub_03[], em02_sub_04[], em02_sub_05[],
	em02_sub_06[], em02_sub_07[], em02_sub_08[], em02_sub_09[], em02_sub_10[], em02_sub_11[], em02_sub_12[],
	em02_sub_13[], em02_sub_14[], em02_sub_15[], em02_sub_16[], em02_sub_17[], em02_sub_18[], em02_sub_19[];

const Uint16 *const em02_sub_tbl[] = {
	em02_sub_00, em02_sub_01, em02_sub_02, em02_sub_03,
	em02_sub_04, em02_sub_05, em02_sub_06, em02_sub_07,
	em02_sub_08, em02_sub_09, em02_sub_10, em02_sub_11,
	em02_sub_12, em02_sub_13, em02_sub_14, em02_sub_15,
	em02_sub_16, em02_sub_17, em02_sub_18, em02_sub_19,
};

/* CMD_SUB( 0 ) */
const Uint16 em02_sub_00[] = {
	ANSWER_START,
	CMD_IF( IS_LEVEL_LE( 4 ) ),
		CMD_IF( IS_CHANCE( 2 ) ),
			CMD_GUARD,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 8 ) ),
			CMD_IF( IS_CHANCE( 4 ) ),
				CMD_GUARD,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 12 ) ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_GUARD,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 16 ) ),
					CMD_IF( IS_CHANCE( 14 ) ),
						CMD_GUARD,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_LEVEL_LE( 20 ) ),
						CMD_IF( IS_CHANCE( 18 ) ),
							CMD_GUARD,
						CMD_ENDIF,
					CMD_ELSE,
						CMD_IF( IS_LEVEL_LE( 24 ) ),
							CMD_IF( IS_CHANCE( 24 ) ),
								CMD_GUARD,
							CMD_ENDIF,
						CMD_ELSE,
							CMD_IF( IS_LEVEL_LE( 28 ) ),
								CMD_IF( IS_CHANCE( 26 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ELSE,
								CMD_IF( IS_CHANCE( 30 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ENDIF,
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ONE_WAIT,
	ANSWER_STOP,
	SUB_RETURN,
};

/* CMD_SUB( 1 ) */
const Uint16 em02_sub_01[] = {
	CMD_IF( IS_EM_AIR ),
		CMD_WAIT( 10 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 96 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x4500 ),
			CMD_ELSE,
				CMD_ATCK( 0x4100 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2500 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 2 ) */
const Uint16 em02_sub_02[] = {
	CMD_IF( IS_NEAR( 224 ) ),
		CMD_JUMP( 0x2600, 0x0102, 32 ),
	CMD_ELSE,
		CMD_JUMP( 0x4200, 0x0181, 40 ),
	CMD_ENDIF,
	CMD_IF( IS_FAR( 96 ) ),
		ONE_WAIT,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 10 ) ),
			ONE_WAIT,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 20 ) ),
				CMD_IF( IS_RANDOM ),
					ONE_WAIT,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_ATCK( 0x0000 ),
					CMD_ELSE,
						CMD_ATCK( 0x0400 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 26 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_ATCK( 0x4500 ),
					CMD_ELSE,
						CMD_ATCK( 0x4100 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_IF( IS_RANDOM ),
							CMD_ATCK( 0x0100 ),
							CMD_ATCK( 0x4100 ),
						CMD_ELSE,
							CMD_ATCK( 0x0000 ),
							CMD_ATCK( 0x4000 ),
						CMD_ENDIF,
					CMD_ELSE,
						CMD_IF( IS_RANDOM ),
							CMD_ATCK( 0x4400 ),
							CMD_SPECIAL( 0x4841 ),
						CMD_ELSE,
							CMD_ATCK( 0x2500 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em02_sub_03[] = {
	CMD_IF( IS_NEAR( 176 ) ),
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2200, 0xff82, 1 ),
			CMD_ELSE,
				CMD_JUMP( 0x4600, 0xff82, 1 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2600, 0xff82, 1 ),
			CMD_ELSE,
				CMD_JUMP( 0x4200, 0xff82, 1 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_EM_AIR ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2200, 0x0181, 48 ),
			CMD_ELSE,
				CMD_JUMP( 0x4600, 0x0181, 48 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x2600, 0x0181, 40 ),
			CMD_ELSE,
				CMD_JUMP( 0x4200, 0x0181, 40 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em02_sub_04[] = {
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_ATCK_OUT ),
			CMD_IF( IS_RANDOM ),
				CMD_THROW( 0x0000 ),
			CMD_ELSE,
				CMD_THROW( 0x0100 ),
			CMD_ENDIF,
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_GROOVE( 4 ) ),
					CMD_MAX( 0x0000 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em02_sub_05[] = {
	CMD_JUMP( 0x2600, 0xff81, 112 ),
	CMD_IF( IS_EM_SHOT_FAR( 80 ) ),
		CMD_GUARD,
		ONE_WAIT,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em02_sub_06[] = {
	CMD_IF( IS_NEAR( 88 ) ),
		CMD_ATCK( 0x4000 ),
		CMD_SPECIAL( 0x4841 ),
	CMD_ELSE,
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 7 ) */
const Uint16 em02_sub_07[] = {
	CMD_IF( IS_NEAR( 88 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				ANSWER_STOP,
				EM_HIGH_WAIT( 64 ),
				ANSWER_START,
				CMD_ATCK( 0x4000 ),
			CMD_ELSE,
				ANSWER_STOP,
				EM_HIGH_WAIT( 60 ),
				ANSWER_START,
				CMD_ATCK( 0x0400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				ANSWER_STOP,
				EM_HIGH_WAIT( 60 ),
				ANSWER_START,
				CMD_ATCK( 0x4500 ),
			CMD_ELSE,
				ANSWER_STOP,
				EM_HIGH_WAIT( 64 ),
				ANSWER_START,
				CMD_ATCK( 0x4100 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_NEAR( 104 ) ),
			CMD_IF( IS_RANDOM ),
				ANSWER_STOP,
				EM_HIGH_WAIT( 60 ),
				ANSWER_START,
				CMD_ATCK( 0x4500 ),
			CMD_ELSE,
				ANSWER_STOP,
				GUARD_WAIT,
				ANSWER_START,
				CMD_ATCK( 0x4500 ),
			CMD_ENDIF,
		CMD_ELSE,
			ONE_WAIT,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em02_sub_08[] = {
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4200, 0xff81, 40 ),
		SHOT_OUT_WAIT,
		CMD_SPECIAL( 0x0820 ),
	CMD_ELSE,
		CMD_ATCK( 0x2400 ),
		CMD_SPECIAL( 0x2840 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 9 ) */
const Uint16 em02_sub_09[] = {
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x2400 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 10 ) */
const Uint16 em02_sub_10[] = {
	CMD_IF( IS_HIT_37 ),
		CMD_IF( IS_EM_DOWN ),
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_CHARGE( 48 ),
			CMD_ELSE,
				CMD_IF( IS_GROOVE( 4 ) ),
					CMD_MAX( 0x0000 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 11 ) */
const Uint16 em02_sub_11[] = {
	CMD_IF( IS_MAX ),
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_WAIT( 8 ),
		CMD_ELSE,
			CMD_IF( IS_EM_DOWN ),
				CMD_WAIT( 2 ),
			CMD_ENDIF,
		CMD_ENDIF,
		CMD_IF( IS_FAR( 128 ) ),
			CMD_SPECIAL( 0x4800 ),
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SUPER( 0x1030 ),
				CMD_ELSE,
					CMD_SUPER( 0x1050 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_ATCK( 0x2400 ),
					CMD_SPECIAL( 0x2840 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2820 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 12 ) */
const Uint16 em02_sub_12[] = {
	CMD_JUMP( 0x2600, 0x0181, 80 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 13 ) */
const Uint16 em02_sub_13[] = {
	CMD_JUMP( 0x4600, 0x0182, 1 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 14 ) */
const Uint16 em02_sub_14[] = {
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 15 ) */
const Uint16 em02_sub_15[] = {
	JUMP_CATCH( 0x0001, 0x0101, 24 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 16 ) */
const Uint16 em02_sub_16[] = {
	CMD_JUMP( 0x4200, 0x0102, 34 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 17 ) */
const Uint16 em02_sub_17[] = {
	CMD_JUMP( 0x2600, 0xff02, 2 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 18 ) */
const Uint16 em02_sub_18[] = {
	CMD_JUMP( 0x2600, 0x0001, 80 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 19 ) */
const Uint16 em02_sub_19[] = {
	CMD_JUMP( 0x2600, 0x0001, 80 ),
	SUB_RETURN,
};

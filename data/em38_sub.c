/* Athena (fighter 38): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM26_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em38_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em38_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em38_sub_tbl[];
extern const Uint16 em38_sub_00[], em38_sub_01[], em38_sub_02[], em38_sub_03[], em38_sub_04[], em38_sub_05[],
	em38_sub_06[], em38_sub_07[], em38_sub_08[], em38_sub_09[], em38_sub_10[], em38_sub_11[], em38_sub_12[],
	em38_sub_13[], em38_sub_14[], em38_sub_15[], em38_sub_16[], em38_sub_17[], em38_sub_18[], em38_sub_19[];

const Uint16 *const em38_sub_tbl[] = {
	em38_sub_00, em38_sub_01, em38_sub_02, em38_sub_03,
	em38_sub_04, em38_sub_05, em38_sub_06, em38_sub_07,
	em38_sub_08, em38_sub_09, em38_sub_10, em38_sub_11,
	em38_sub_12, em38_sub_13, em38_sub_14, em38_sub_15,
	em38_sub_16, em38_sub_17, em38_sub_18, em38_sub_19,
};

/* CMD_SUB( 0 ) */
const Uint16 em38_sub_00[] = {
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
const Uint16 em38_sub_01[] = {
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2000 ),
			CMD_ELSE,
				CMD_ATCK( 0x2400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2100 ),
			CMD_ELSE,
				CMD_ATCK( 0x2500 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x0000 ),
			CMD_ELSE,
				CMD_ATCK( 0x0400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x0100 ),
			CMD_ELSE,
				CMD_ATCK( 0x0500 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 2 ) */
const Uint16 em38_sub_02[] = {
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2000 ),
			CMD_ELSE,
				CMD_ATCK( 0x2400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2100 ),
			CMD_ELSE,
				CMD_ATCK( 0x2500 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 28 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x4400 ),
			CMD_ELSE,
				CMD_ATCK( 0x4500 ),
				CMD_IF( IS_GROOVE( 3 ) ),
					CMD_IF( IS_HIT_37 ),
						CMD_IF( IS_EM_DOWN ),
							CMD_CHARGE( 64 ),
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_GROOVE( 4 ) ),
						CMD_MAX( 0x0000 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM_4 ),
				CMD_ATCK( 0x2404 ),
			CMD_ELSE,
				CMD_ATCK( 0x4000 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em38_sub_03[] = {
	CMD_IF( IS_CHANCE( 26 ) ),
		CMD_IF( IS_CHANCE( 6 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x0200, 0x0102, 20 ),
			CMD_ELSE,
				CMD_JUMP( 0x2602, 0x0102, 20 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_JUMP( 0x4600, 0x0102, 20 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 6 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x0200, 0x0102, 8 ),
			CMD_ELSE,
				CMD_JUMP( 0x2602, 0x0102, 12 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_JUMP( 0x4600, 0x0102, 16 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em38_sub_04[] = {
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_EM_ATCK_OUT ),
			CMD_IF( IS_RANDOM ),
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x0840 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2840 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_THROW( 0x0000 ),
				CMD_ELSE,
					CMD_THROW( 0x0100 ),
				CMD_ENDIF,
				CMD_IF( IS_GROOVE( 3 ) ),
					CMD_CHARGE( 48 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 5 ) */
const Uint16 em38_sub_05[] = {
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0100 ),
			CMD_ATCK( 0x2100 ),
		CMD_ELSE,
			CMD_ATCK( 0x0500 ),
			CMD_ATCK( 0x2500 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_CHANCE( 10 ) ),
			ATCK_REQ( 0x0100 ),
			CMD_ATCK( 0x0100 ),
		CMD_ELSE,
			ATCK_REQ( 0x0500 ),
			CMD_ATCK( 0x0500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 6 ) */
const Uint16 em38_sub_06[] = {
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_FAR( 96 ) ),
			CMD_JUMP( 0x1080, 0x0102, 18 ),
		CMD_ELSE,
			CMD_IF( IS_EM_AIR ),
				CMD_JUMP( 0x1060, 0x0102, 18 ),
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 16 ) ),
					CMD_SUPER( 0x1060 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SUPER( 0x3060 ),
					CMD_ELSE,
						CMD_SUPER( 0x1060 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 16 ) ),
			CMD_JUMP( 0x1080, 0x0102, 18 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x3080, 0x0102, 18 ),
			CMD_ELSE,
				CMD_JUMP( 0x5080, 0x0102, 18 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	CMD_IF( IS_HIT_37 ),
		CMD_IF( IS_EM_DOWN ),
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_CHARGE( 64 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 7 ) */
const Uint16 em38_sub_07[] = {
	CMD_IF( IS_FAR( 128 ) ),
		CMD_JUMP( 0x4830, 0x0102, 18 ),
	CMD_ELSE,
		CMD_IF( IS_NEAR( 64 ) ),
			CMD_JUMP( 0x0830, 0x0002, 18 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_JUMP( 0x0830, 0x0102, 18 ),
			CMD_ELSE,
				CMD_JUMP( 0x2830, 0x0102, 18 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em38_sub_08[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2800 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4800 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0800 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 9 ) */
const Uint16 em38_sub_09[] = {
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 10 ) */
const Uint16 em38_sub_10[] = {
	CMD_IF( IS_RANDOM ),
		EM_SHOT_WAIT( 96 ),
	CMD_ELSE,
		EM_SHOT_WAIT( 144 ),
	CMD_ENDIF,
	CMD_SPECIAL( 0x0820 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 11 ) */
const Uint16 em38_sub_11[] = {
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0810 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2810 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x4810 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 12 ) */
const Uint16 em38_sub_12[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2850 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x0850 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x4850 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 13 ) */
const Uint16 em38_sub_13[] = {
	CMD_IF( IS_RANDOM ),
		CMD_ATCK( 0x0500 ),
		CMD_ATCK( 0x4500 ),
	CMD_ELSE,
		ATCK_REQ( 0x0500 ),
		CMD_ATCK( 0x0500 ),
		CMD_ATCK( 0x4500 ),
	CMD_ENDIF,
	CMD_IF( IS_HIT_37 ),
		CMD_IF( IS_EM_DOWN ),
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_CHARGE( 64 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 14 ) */
const Uint16 em38_sub_14[] = {
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 15 ) */
const Uint16 em38_sub_15[] = {
	CMD_IF( IS_RANDOM_4 ),
		CMD_IF( IS_RANDOM ),
			CMD_JUMP( 0x2810, 0x0102, 4 ),
		CMD_ELSE,
			CMD_JUMP( 0x0810, 0x0102, 2 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM_4 ),
			CMD_JUMP( 0x4600, 0x0102, 1 ),
		CMD_ELSE,
			CMD_JUMP( 0x4200, 0x0102, 1 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 16 ) */
const Uint16 em38_sub_16[] = {
	CMD_JUMP( 0x4600, 0x0102, 16 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 17 ) */
const Uint16 em38_sub_17[] = {
	CMD_ATCK( 0x4500 ),
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_IF( IS_HIT_37 ),
			CMD_IF( IS_EM_DOWN ),
				CMD_CHARGE( 64 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 18 ) */
const Uint16 em38_sub_18[] = {
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_IF( IS_LEVEL_LE( 16 ) ),
			CMD_SUPER( 0x1080 ),
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 20 ) ),
				CMD_SUPER( 0x3080 ),
			CMD_ELSE,
				CMD_SUPER( 0x5080 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_ATCK( 0x2100 ),
		CMD_SPECIAL( 0x0800 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 19 ) */
const Uint16 em38_sub_19[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x0800 ),
		CMD_JUMP( 0x4830, 0x0102, 18 ),
	CMD_ELSE,
		CMD_IF( IS_GAUGE( 48 ) ),
			CMD_IF( IS_LEVEL_LE( 16 ) ),
				CMD_SUPER( 0x1080 ),
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 20 ) ),
					CMD_SUPER( 0x3080 ),
				CMD_ELSE,
					CMD_SUPER( 0x5080 ),
				CMD_ENDIF,
			CMD_ENDIF,
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_IF( IS_HIT_37 ),
					CMD_IF( IS_EM_DOWN ),
						CMD_CHARGE( 64 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* Ken (fighter 01): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part of
   EM01_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em01_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em01_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em01_sub_tbl[];
extern const Uint16 em01_sub_00[], em01_sub_01[], em01_sub_02[], em01_sub_03[], em01_sub_04[], em01_sub_05[],
	em01_sub_06[], em01_sub_07[], em01_sub_08[], em01_sub_09[], em01_sub_10[], em01_sub_11[], em01_sub_12[],
	em01_sub_13[], em01_sub_14[];

const Uint16 *const em01_sub_tbl[] = {
	em01_sub_00, em01_sub_01, em01_sub_02, em01_sub_03,
	em01_sub_04, em01_sub_05, em01_sub_06, em01_sub_07,
	em01_sub_08, em01_sub_09, em01_sub_10, em01_sub_11,
	em01_sub_12, em01_sub_13, em01_sub_14,
};

/* CMD_SUB( 0 ) */
const Uint16 em01_sub_00[] = {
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

/* CMD_SUB( 1 ) */
const Uint16 em01_sub_01[] = {
	CMD_IF( IS_HIT_37 ),
		CMD_IF( IS_EM_DOWN ),
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_CHARGE( 64 ),
				CMD_ELSE,
					CMD_CHARGE( 48 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_GROOVE( 4 ) ),
					CMD_MAX( 0x0000 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 2 ) */
const Uint16 em01_sub_02[] = {
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x2000 ),
			CMD_ELSE,
				CMD_ATCK( 0x2400 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x4000 ),
			CMD_ELSE,
				CMD_ATCK( 0x4400 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x0400 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em01_sub_03[] = {
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 48 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 4 ) */
const Uint16 em01_sub_04[] = {
	CMD_JUMP( 0x0000, 0x0100, 0 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em01_sub_05[] = {
	CMD_JUMP( 0x0000, 0xff00, 0 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em01_sub_06[] = {
	CMD_JUMP( 0x0600, 0x0102, 30 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em01_sub_07[] = {
	CMD_JUMP( 0x4200, 0x0101, 64 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em01_sub_08[] = {
	CMD_JUMP( 0x4600, 0x0102, 36 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 9 ) */
const Uint16 em01_sub_09[] = {
	CMD_IF( IS_GAUGE( 96 ) ),
		CMD_SUPER( 0x3040 ),
	CMD_ELSE,
		ANSWER_WAIT,
		CMD_SPECIAL( 0x0800 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 10 ) */
const Uint16 em01_sub_10[] = {
	CMD_IF( IS_GAUGE( 48 ) ),
		CMD_IF( IS_RANDOM ),
			CMD_SUPER( 0x5040 ),
		CMD_ELSE,
			CMD_SUPER( 0x5050 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_SPECIAL( 0x4800 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 11 ) */
const Uint16 em01_sub_11[] = {
	WALK_DIST_TIME( 64, 30 ),
	SUB_RETURN,
};

/* CMD_SUB( 12 ) */
const Uint16 em01_sub_12[] = {
	WALK_NEAR_TIME( 48, 20 ),
	SUB_RETURN,
};

/* CMD_SUB( 13 ) */
const Uint16 em01_sub_13[] = {
	WALK_NEAR_TIME( 48, 30 ),
	SUB_RETURN,
};

/* CMD_SUB( 14 ) */
const Uint16 em01_sub_14[] = {
	CMD_IF( IS_MAX ),
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_WAIT( 8 ),
		CMD_ELSE,
			CMD_IF( IS_EM_DOWN ),
				CMD_WAIT( 2 ),
			CMD_ENDIF,
		CMD_ENDIF,
		CMD_IF( IS_FAR( 128 ) ),
			CMD_IF( IS_RANDOM ),
				CMD_SPECIAL( 0x2820 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2810 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_SUPER( 0x5050 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2800 ),
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x28a0 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2810 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

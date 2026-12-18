/* Guile (fighter 03): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM03_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em03_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em03_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em03_sub_tbl[];
extern const Uint16 em03_sub_00[], em03_sub_01[], em03_sub_02[], em03_sub_03[], em03_sub_04[], em03_sub_05[],
	em03_sub_06[], em03_sub_07[], em03_sub_08[], em03_sub_09[], em03_sub_10[], em03_sub_11[];

const Uint16 *const em03_sub_tbl[] = {
	em03_sub_00, em03_sub_01, em03_sub_02, em03_sub_03,
	em03_sub_04, em03_sub_05, em03_sub_06, em03_sub_07,
	em03_sub_08, em03_sub_09, em03_sub_10, em03_sub_11,
};

/* CMD_SUB( 0 ) */
const Uint16 em03_sub_00[] = {
	CMD_IF( IS_NEAR( 48 ) ),
		CMD_IF( IS_CHANCE( 4 ) ),
			CMD_ROLL,
		CMD_ELSE,
			CMD_IF( IS_EM_ATCK_OUT ),
				CMD_IF( IS_RANDOM ),
					CMD_THROW( 0x0000 ),
				CMD_ELSE,
					CMD_THROW( 0x0100 ),
				CMD_ENDIF,
				CMD_IF( IS_GROOVE( 3 ) ),
					CMD_CHARGE( 64 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 1 ) */
const Uint16 em03_sub_01[] = {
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
const Uint16 em03_sub_02[] = {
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
const Uint16 em03_sub_03[] = {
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
const Uint16 em03_sub_04[] = {
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x2408 ),
		CMD_ELSE,
			CMD_ATCK( 0x2404 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0408 ),
		CMD_ELSE,
			CMD_IF( IS_RANDOM ),
				CMD_ATCK( 0x4004 ),
			CMD_ELSE,
				CMD_ATCK( 0x4408 ),
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em03_sub_05[] = {
	CMD_JUMP( 0x2600, 0x0001, 128 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em03_sub_06[] = {
	CMD_JUMP( 0x2600, 0x0101, 48 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em03_sub_07[] = {
	CMD_JUMP( 0x4600, 0x0101, 128 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em03_sub_08[] = {
	CMD_JUMP( 0x4600, 0x0102, 32 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 9 ) */
const Uint16 em03_sub_09[] = {
	CMD_JUMP( 0x4600, 0x0001, 128 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 10 ) */
const Uint16 em03_sub_10[] = {
	CMD_JUMP( 0x4200, 0x0102, 36 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 11 ) */
const Uint16 em03_sub_11[] = {
	CMD_IF( IS_MAX ),
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_WAIT( 8 ),
		CMD_ENDIF,
		CMD_IF( IS_NEAR( 112 ) ),
			CMD_IF( IS_EM_AIR ),
				CMD_SPECIAL( 0x4800 ),
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_IF( IS_GAUGE( 48 ) ),
						CMD_IF( IS_LEVEL_GE( 20 ) ),
							ATCK_REQ( 0x0500 ),
							CMD_SUPER( 0x1020 ),
						CMD_ELSE,
							ATCK_REQ( 0x0500 ),
							CMD_SPECIAL( 0x0810 ),
						CMD_ENDIF,
					CMD_ELSE,
						ATCK_REQ( 0x0500 ),
						CMD_SPECIAL( 0x4800 ),
					CMD_ENDIF,
				CMD_ELSE,
					ATCK_REQ( 0x2100 ),
					CMD_SPECIAL( 0x0800 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x4810 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

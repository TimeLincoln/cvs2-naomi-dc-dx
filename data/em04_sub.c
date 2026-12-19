/* Zangief (fighter 04): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM04_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em04_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em04_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em04_sub_tbl[];
extern const Uint16 em04_sub_00[], em04_sub_01[], em04_sub_02[], em04_sub_03[], em04_sub_04[], em04_sub_05[],
	em04_sub_06[], em04_sub_07[];

const Uint16 *const em04_sub_tbl[] = {
	em04_sub_00, em04_sub_01, em04_sub_02, em04_sub_03,
	em04_sub_04, em04_sub_05, em04_sub_06, em04_sub_07,
};

/* CMD_SUB( 0 ) */
const Uint16 em04_sub_00[] = {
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
				CMD_ELSE,
					CMD_IF( IS_GROOVE( 4 ) ),
						CMD_MAX( 0x0000 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 1 ) */
const Uint16 em04_sub_01[] = {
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
const Uint16 em04_sub_02[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x0810 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x0870 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em04_sub_03[] = {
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
const Uint16 em04_sub_04[] = {
	CMD_IF( IS_MAX ),
		CMD_IF( IS_LEVEL_LE( 20 ) ),
			CMD_WAIT( 8 ),
		CMD_ENDIF,
		CMD_IF( IS_RANDOM ),
			CMD_IF( IS_RANDOM_4 ),
				CMD_SPECIAL( 0x2830 ),
			CMD_ELSE,
				CMD_SPECIAL( 0x2840 ),
			CMD_ENDIF,
		CMD_ELSE,
			CMD_SPECIAL( 0x4820 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 5 ) */
const Uint16 em04_sub_05[] = {
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4202, 0x0102, 28 ),
	CMD_ELSE,
		CMD_JUMP( 0x2602, 0x0102, 28 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em04_sub_06[] = {
	CMD_IF( IS_RANDOM ),
		CMD_JUMP( 0x4200, 0x0102, 24 ),
	CMD_ELSE,
		CMD_JUMP( 0x4600, 0x0102, 24 ),
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em04_sub_07[] = {
	CMD_IF( IS_RANDOM ),
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0000 ),
		CMD_ELSE,
			CMD_ATCK( 0x0100 ),
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_ATCK( 0x0400 ),
		CMD_ELSE,
			CMD_ATCK( 0x0500 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* Terry Bogard (fighter 18): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A
   part of EM12_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em18_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em18_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em18_sub_tbl[];
extern const Uint16 em18_sub_00[], em18_sub_01[], em18_sub_02[], em18_sub_03[];

const Uint16 *const em18_sub_tbl[] = {
	em18_sub_00, em18_sub_01, em18_sub_02, em18_sub_03,
};

/* CMD_SUB( 0 ) */
const Uint16 em18_sub_00[] = {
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
const Uint16 em18_sub_01[] = {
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
const Uint16 em18_sub_02[] = {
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
const Uint16 em18_sub_03[] = {
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 48 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

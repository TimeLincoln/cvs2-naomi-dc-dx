/* Vice (fighter 26): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part of
   EM1A_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em26_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em26_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em26_sub_tbl[];
extern const Uint16 em26_sub_00[], em26_sub_01[], em26_sub_02[];

const Uint16 *const em26_sub_tbl[] = {
	em26_sub_00, em26_sub_01, em26_sub_02,
};

/* CMD_SUB( 0 ) */
const Uint16 em26_sub_00[] = {
	CMD_IF( IS_MAX ),
		CMD_IF( IS_LEVEL_GE( 20 ) ),
			CMD_IF( IS_GAUGE( 48 ) ),
				CMD_IF( IS_NEAR( 48 ) ),
					CMD_SUPER( 0x1030 ),
				CMD_ELSE,
					CMD_SUPER( 0x10a0 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_NEAR( 64 ) ),
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x2800 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2860 ),
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_RANDOM ),
						CMD_SPECIAL( 0x2840 ),
					CMD_ELSE,
						CMD_SPECIAL( 0x2880 ),
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_WAIT( 8 ),
			CMD_IF( IS_NEAR( 64 ) ),
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2800 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2860 ),
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_RANDOM ),
					CMD_SPECIAL( 0x2840 ),
				CMD_ELSE,
					CMD_SPECIAL( 0x2880 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 1 ) */
const Uint16 em26_sub_01[] = {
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
const Uint16 em26_sub_02[] = {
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
	SUB_RETURN,
};

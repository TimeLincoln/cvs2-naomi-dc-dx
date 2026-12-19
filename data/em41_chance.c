/* Rock Howard (fighter 41): the computer's play, its chances (kakuritu_sub): for each level of
   play, 32 bits, of which one is taken at random. A part of EM29_DAT.BIN on the Dreamcast; PL_ADRS's
   bin_emr points here. */
#include "work.h"

extern const Sint32 em41_chance[];

const Sint32 em41_chance[] = {
	0x00000007, 0x0000001f, 0x0000007f, 0x000000ff, 0x000000ff, 0x000003ff,
	0x000007ff, 0x00000fff, 0x00001fff, 0x00001fff, 0x00001fff, 0x00003fff,
	0x00007fff, 0x0000ffff, 0x0001ffff, 0x0003ffff, 0x0003ffff, 0x000fffff,
	0x001fffff, 0x003fffff, 0x007fffff, 0x00ffffff, 0x01ffffff, 0x03ffffff,
	0x0fffffff, 0x1fffffff, 0x3fffffff, 0xffffffff, 0xffffffff, 0xffffffff,
	0xffffffff, 0xffffffff,
};

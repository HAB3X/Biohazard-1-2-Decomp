/* NETWK.BIN: stopping the sound streams.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/sys/adxs03.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define str_master_vol McActConChk

#include "common.h"
#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/game.h"

void str_master_vol(int update);
void McActMain(void);

// src: MH1 0x00100B10
void str_stop_all(void) {
    McActMain();
    str_master_vol(0);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_00598B60(void) {
    McActFormatSet(0);
}

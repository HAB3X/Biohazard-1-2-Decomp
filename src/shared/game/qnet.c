/* GAME.BIN: tests the state byte at D_00720BD3. Monster Hunter 2's quest network test compiles to the same bytes and
   gave the name; the byte lies in the map screen's work and charmove.c passes a character, so the name is doubtful.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/gm_sub/qnet.c. */

#define gQNet D_00720BD3
#include "mh2/qnet.h"

extern QNet gQNet;

/* 1 when the byte equals the donor's QNET_STATE_RUN. */
// src: MH2 0x008FE980
s32 QuestNet_IsRunning(void) {
    return gQNet.state == QNET_STATE_RUN;
}

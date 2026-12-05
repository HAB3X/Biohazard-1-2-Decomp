/* File 2: rewinds a lobby message and clears its extra word (CCnNetMsg's read-top). */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cnmsg01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
#include "cngnet.h"

void CngNet_MSG_ReadTop(CCnNetMsg *);

void func_001CE750(CCnNetMsg *m);

/* likely: CCnNetMsg_CnReadTop (high; same code as the mh1-xbox function; MH1 symbol neighbours) */
// src: MH1 0x002305A0
void func_001CE750(CCnNetMsg *m) {
    CngNet_MSG_ReadTop(m);
    m->x14 = 0;
}

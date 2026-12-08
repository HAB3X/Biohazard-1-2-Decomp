/* Resets a lobby message buffer: points it at its storage and empties it. The code matches Monster Hunter 2's
   Anim_LoadPlayer, but the donor's animation names don't fit what Outbreak calls here.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c. */
#include "mh2/common.h"
#include "cngnet.h"

void CngNet_MSG_Init(CNGMSG *m, u8 *buf, s32 cap);
void CngNet_MSG_Clear(CNGMSG *m);

/* Sets up a message over a buffer and empties it. */
// src: MH2 0x00328920
void tmplCCnNetMsg_CnClear(CNGMSG *m, u8 *buf, s32 cap) {
    CngNet_MSG_Init(m, buf, cap);
    CngNet_MSG_Clear(m);
}

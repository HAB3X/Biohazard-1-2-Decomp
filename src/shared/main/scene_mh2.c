/* The lobby message class's write: it only forwards to the library's message buffer write. The code matches Monster
   Hunter 2's Quest_TeardownNet, but the donor's quest names don't fit what Outbreak calls here.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c. */
#include "mh2/common.h"
#include "cngnet.h"

void CngNet_MSG_Write(CNGMSG *m, u8 *src, s32 n);

/* Appends n bytes to a message. */
// src: MH2 0x00327810
// src: MH1-SYM 0x002305D0
void CCnNetMsg_CnWrite(CNGMSG *m, u8 *src, s32 n) {
    CngNet_MSG_Write(m, src, n);
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_patch.c */
/* NETWK.BIN: checking a patch from the lobby server.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_patch.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"

/* _cnet_RecvFromLbs_ReqestPatchLineCheck: answers the lobby server's line test during log-in (server request
   0x6124). The server sends a two-byte number and the game sends the same number straight back, which shows the line
   works. Nothing is done unless the first of the lobby connection's background jobs (burst job 0, the
   log-in's) is running.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x0070AE50
// src: MH1 0x005ACDF0
void _cnet_RecvFromLbs_ReqestPatchLineCheck(void) {
    u16 value;

    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_Word(&value);
        __cnet_Send_PatchLineCheck(value);
    }
}

/* __cnet_CheckCheckSum: checks that a block of data arrived undamaged. The sender adds all the bytes up and sends
   the total along; this adds them up again and compares. In: buf, the bytes; n, how many; sum, the total that was
   sent. Out: 1 when the totals agree, 0 when not.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x0070B090
// src: MH1 0x005AD030
s32 __cnet_CheckCheckSum(u8 *buf, u32 n, u32 sum) {
    u32 i;
    u32 total = 0;

    for (i = 0; i < n; i++) {
        total += *buf++;
    }
    return sum == total;
}

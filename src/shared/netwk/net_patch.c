/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_patch.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_PatchEnd __cnet_Send_PatchFinish
#define LobbyNet_SendPatchEnd cnLBS_Answer_PatchFinish
#define LobbyMsg_RecvU16 __cnet_Recv_Word
#define LobbySrvReq_PatchAck _cnet_RecvFromLbs_ReqestPatchLineCheck
#define NetPatch_CheckSum __cnet_CheckCheckSum
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"

s32 strncpy(s32, s32, u32);

void LobbyNotify_PatchHeader(void);

void NetPatch_ReadHeader(void);

void LobbyNotify_PatchData(void);

void NetPatch_ReadData(void);


/* the server's request 6124: u16, answered with the same u16 */
// src: MH2 0x0070AE50
// src: MH1 0x005ACDF0
void LobbySrvReq_PatchAck(void) {
    u16 value;

    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        LobbyMsg_RecvU16(&value);
        __cnet_Send_PatchLineCheck(value);
    }
}

s32 __cnet_Send_PatchLineCheck(u16 value);

void LobbyNotify_6123(void);

void LobbySrvReq_PatchEnd(void);

s32 LobbyNet_SendPatchEnd(void);

s32 LobbyPkt_PatchEnd(void);

s32 LobbyNet_GetPatchInfo(NetPatchInfo *info);


/* 1 if the bytes of buf add up to sum */
// src: MH2 0x0070B090
// src: MH1 0x005AD030
s32 NetPatch_CheckSum(u8 *buf, u32 n, u32 sum) {
    u32 i;
    u32 total = 0;

    for (i = 0; i < n; i++) {
        total += *buf++;
    }
    return sum == total;
}

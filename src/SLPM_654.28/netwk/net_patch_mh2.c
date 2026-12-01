/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_patch.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_PatchEnd __cnet_Send_PatchFinish
#define LobbyNet_SendPatchEnd cnLBS_Answer_PatchFinish

#include "mh2/common.h"
#include "mh2/lobby_net.h"

s32 strncpy(s32, s32, u32);

void LobbyNotify_PatchHeader(void);

void NetPatch_ReadHeader(void);

void LobbyNotify_PatchData(void);

void NetPatch_ReadData(void);

void LobbySrvReq_PatchAck(void);

s32 __cnet_Send_PatchLineCheck(u16 value);

void LobbyNotify_6123(void);

void LobbySrvReq_PatchEnd(void);


/* the reply to 6125 */
// src: MH2 0x0070AFB0
// src: MH1-SYM lobby 0x005ACF50
s32 LobbyNet_SendPatchEnd(void) {
    LobbyPkt_PatchEnd();
    return 0;
}

s32 LobbyPkt_PatchEnd(void);

s32 LobbyNet_GetPatchInfo(NetPatchInfo *info);

s32 NetPatch_CheckSum(u8 *buf, u32 n, u32 sum);

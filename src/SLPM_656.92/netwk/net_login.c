/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/net_login.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_login.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gLobbyRecvHdr recv_header
#define LobbySrvReq_6189 _cnet_RecvFromLbs_AnswerBillEstimate
#define LobbyNotify_CharaList _cnet_RecvFromLbs_NoticeUserId
#define NetLogin_Done __cnet_Login_Return
#define gLobbyNet CnetSys_w
#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/lobby_globals.h"
#include "mh2/net_codes.h"

void func_00556040(void);

/* The notification 6104: ends the login task (NetLogin_Done) while it runs. */
// src: MH2 0x00707730
void func_00556040(void) {
    if (gLobbyNet.task[NET_TASK_LOGIN].active != 0) {
        NetLogin_Done();
    }
}

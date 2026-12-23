/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_party.c */
/* NETWK.BIN: the answer to the server's message and the users a search found.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_party.c. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "net_party_decls.h"
#include "capcom/lobby_cmd.h"

/* Answers the server's message to the players (0x6706).
   File 1 JP/US + File 2 only. */
// src: MH2 0x0070AAD0
void cnLBS_AnswerAdminMessage(void) {
    SetSendCommand(&send_work, LOBBY_CMD_ADMIN_MESSAGE);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* _cnet_RecvFromLbs_AnswerUserSearch: message from the lobby server, answer user search.
   The answer to requests 0x6709 and 0x670A: the id, handle and mini data of each user found.
   File 1 JP/US + File 2 only. */
void _cnet_RecvFromLbs_AnswerUserSearch(void) {
    if (CnetSys_w.rres == 0) {
        u8 count;
        s32 i;
        u8 *user;
        int r = GetRecvData8(&count, recv_work);

        D_006878A4[0] = count;
        for (user = D_006878A8, i = 0; i < count; user += CNET_USER_SIZE, i++) {
            r = GetRecvDataOption3(user, 8, r);
            r = GetRecvDataOption3(user + 8, 0x10, r);
            r = GetRecvDataOption3(user + 0x1C, CNET_MINI_SIZE, r);
        }
    }
    _cnet_Return_CallBack(0);
}

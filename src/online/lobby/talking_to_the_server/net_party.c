/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_party.c */
/* NETWK.BIN: the answer to the server's message and the users a search found.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_party.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "net_party_decls.h"
#include "capcom/lobby_cmd.h"

/* Tells the lobby server that the player has seen its notice from the service's staff (command 0x6706). Runs when the
   player closes that notice (AdminMessage_Show; File 2's Notice_StepConfirm).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0070AAD0
void cnLBS_AnswerAdminMessage(void) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_ADMIN_MESSAGE, 0xF1));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* _cnet_RecvFromLbs_AnswerUserSearch: takes the lobby server's answer to "find a user" (requests 0x6709 and 0x670A)
   (_cnet_RecvFromLbs: message from the lobby server). If the search worked (result 0), it reads how many users were
   found and then, for each one, the id (8 bytes), the name (16 bytes) and a small block of details from byte 28
   (0x1C, leaving 4 bytes free after the name), into the list of results (gUserSearchResults; the count goes to
   gUserSearchCount). Then it calls the function that was waiting for the answer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerUserSearch(void) {
    if (CnetSys_w.rres == 0) {
        u8 count;
        s32 i;
        u8 *user;
        int r = GetRecvData8(&count, recv_work);

        gUserSearchCount[0] = count;
        for (user = gUserSearchResults, i = 0; i < count; user += CNET_USER_SIZE, i++) {
            r = GetRecvDataOption3(user, 8, r);
            r = GetRecvDataOption3(user + 8, 0x10, r);
            r = GetRecvDataOption3(user + 0x1C, CNET_MINI_SIZE, r);
        }
    }
    _cnet_Return_CallBack(0);
}

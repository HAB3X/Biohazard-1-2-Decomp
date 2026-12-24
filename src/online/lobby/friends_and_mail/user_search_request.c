/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > friends and mail > user_search_request.c */
/* NETWK.BIN: asking the lobby server where a user is, by the user's id. The user search asks it about each of its
 * three ids (message_dialogs_f2.c); the member lookup screen asks it too.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"

/* LobbyReq_SearchUser: lobby request, search user.
   Asks the lobby server where another player is (server request 0x6703), for the "find a user"
   screen. The answer comes later, so the request takes one of the "waiting for the server" slots. In: id, the
   player's id; done, the function to call when the server answers. Out: the slot's number, or -1 when every slot is
   taken and nothing was sent.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x00701C10
int LobbyReq_SearchUser(char *id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SearchUser(id);
        return slot;
    }
    return -1;
}

/* FILE 2 ONLY | online > lobby > chat > chat_data_request_f2.c */
/* NETWK.BIN, File 2: sending chat data to the lobby server as a request. File 1 has no such request.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c, whose request functions have the same
 * shape.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"

/* LobbyReq_ChatData: sends some bytes of chat data to another player through the lobby server (the server's command
   number 0xF7); what the bytes hold is up to the caller (Req: request). The answer comes later, so the request takes
   one of the "waiting for the server" slots. In: to, the other player's id; data and n, the bytes and how many; done,
   the function to call when the server answers. Out: the slot's number, or -1 when every slot is taken and nothing was
   sent. Room_SendMatchData calls it to send the match's data before a match, and RoomMembers_TakeJoiner when a
   player joins the room.
   Name: worked out from what it does (Monster Hunter 2's symbols call the same code LobbyReq_TownMsgTo).
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 0x00700FE0
int LobbyReq_ChatData(void *to, void *data, int n, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_ChatBinaryTU(to, data, n);
        return slot;
    }
    return -1;
}

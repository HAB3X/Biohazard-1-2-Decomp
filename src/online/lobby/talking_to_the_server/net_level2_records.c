/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level2_records.c */
/* NETWK.BIN: asking whether a room's password may be changed, and the start of a rule's answer.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_records.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#define LobbyMsg_GetU8 GetRecvData8
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyRecvData recv_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"


/* cnLBS_Read_RoomPasswordPermission: asks the lobby server whether a room's password may be changed (cnLBS: lobby
   server request). The answer comes later, so the request takes one of the "waiting for the server" slots. In: id, the
   room's number; onReply, the function to call when the server answers. Out: the slot's number, or -1 when every slot
   is taken and nothing was sent.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00716950
// src: MH1 0x005A5CF0
s32 cnLBS_Read_RoomPasswordPermission(s32 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_RoomPasswordPermission(id);
        return i;
    }
    return -1;
}

/* __cnet_Recv_RuleControl: reads the start of the server's answer about a room's rule: the rule's number and one of
   its choices, a byte each. In: rule and choice, where to put them; rest, where to put the place in the message that
   follows them.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00717B40
// src: MH1 0x005A9130
void __cnet_Recv_RuleControl(u8 *rule, u8 *choice, u8 **rest) {
    *rest = LobbyMsg_GetU8(choice, LobbyMsg_GetU8(rule, gLobbyRecvData));
}

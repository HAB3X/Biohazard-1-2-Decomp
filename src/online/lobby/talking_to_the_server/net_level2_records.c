/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level2_records.c */
/* NETWK.BIN: asking whether a room's password may be changed, and the start of a rule's answer.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_records.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#define LobbyMsg_GetU8 GetRecvData8
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyRecvData recv_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"


/* Asks the lobby server whether a room's password may be set (command 0x6602). In: id, the room's number; onReply, the
   function to call when the server answers. Gives back the number of the waiting request, or -1 when all 128 are in use
   and nothing was sent. Runs while a room's rules are read for making or changing a room (__cnet_bgProg_ReadRoomRule).
   Name: from Monster Hunter 1's symbols.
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

/* Reads the start of the server's answer about a room's rule: the rule's number and one of its choices, a byte each.
   In: rule and choice, where to put them; rest, where to put the place in the message just after them, so the caller
   can read on. Runs when that answer arrives (_cnet_RecvFromLbs_AnswerRuleControl).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00717B40
// src: MH1 0x005A9130
void __cnet_Recv_RuleControl(u8 *rule, u8 *choice, u8 **rest) {
    *rest = LobbyMsg_GetU8(choice, LobbyMsg_GetU8(rule, gLobbyRecvData));
}

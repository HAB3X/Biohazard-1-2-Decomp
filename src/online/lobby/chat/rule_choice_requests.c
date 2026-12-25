/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > chat > rule_choice_requests.c */
/* NETWK.BIN: two requests about a room's rules, sent while the lobby shows a room's settings: the name of one
 * choice of a rule and its values. The caller is the room settings reader in cnlbsd.c; both replies go to
 * _cnet_CallBack_Result_RoomRuleCaption. Not chat code: the file waits for the one-tree move.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "rule_choice_requests_decls.h"

/* RoomRule_RequestChoiceName: asks the lobby server for the name of one choice of a room's rule (a rule such as
   "difficulty" has choices such as "easy" and "hard"), for the room settings screen. On the network it is the
   server's question number 0x6608 (the server's numbers are written in hex, as in its list). The answer comes
   later, so the request takes one of the "waiting for the server" slots. In: room, rule and choice, which one;
   done, the function to call when the server answers. Out: the slot's number, or -1 when every slot is taken and
   nothing was sent. The room rules reader (__cnet_bgProg_ReadRoomRule) sends it when a room screen reads a room's
   rules.
   Name: worked out from what it does (Monster Hunter 2's symbols call the same code LobbyReq_TownMsgTo).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00700FE0
int RoomRule_RequestChoiceName(int room, int rule, int choice, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = RoomRule_AskChoiceName(room, rule, choice);
        return slot;
    }
    return -1;
}

/* RoomRule_RequestChoiceValues: asks the lobby server for the settings behind one choice of a room's rule (the
   server's "rule control" question, number 0x660E); what the answer holds is not read yet. The answer comes later,
   so the request takes one of the "waiting for the server" slots. In: room, rule and choice, which one; done, the
   function to call when the server answers. Out: the slot's number, or -1 when every slot is taken and nothing was
   sent. The room rules reader (__cnet_bgProg_ReadRoomRule) sends it when a room screen reads a room's rules.
   Name: worked out from what it does (Monster Hunter 2's symbols call the same code LobbyReq_TownMsgTo).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00700FE0 (the same code as RoomRule_RequestChoiceName, other symbols)
int RoomRule_RequestChoiceValues(int room, int rule, int choice, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleControl(room, rule, choice);
        return slot;
    }
    return -1;
}

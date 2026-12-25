/* FILE 2 ONLY | online > lobby > talking to the server > net_level1_settings_f2.c */
/* NETWK.BIN: File 2's own request for whether a room's rule may be changed.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c.
   Games: File 2 only.
   Versions: Japanese. */
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyNet CnetSys_w
#include "capcom/common_9.h"
#include "capcom/item_2.h"
#include "capcom/scene_2.h"
#include "capcom/em_2.h"
#include "capcom/player.h"
#include "capcom/save.h"
#include "capcom/pad_2.h"
#include "capcom/lobby_net.h"
s32 __cnet_SendReq_SendMail(u8 *user_id, u8 *text);
s32 __cnet_SendSet_MiniDataRegist(u8 *data, s32 len);

s32 PersonalData_RequestSendF2(u8 *data, s32 len, void (*onReply)(NetMsg, NetMsg *));
s32 Mail_RequestSendF2(u8 *user_id, u8 *text, void (*onReply)(NetMsg, NetMsg *));

/* File 2's request that saves the player's short profile (the details other players see) on the lobby server (command
   0x6190). In: data and len, the profile and its length in bytes; onReply, the function to call when the server
   answers. Gives back the number of the waiting request, or -1 when all 128 are in use and nothing was sent. Runs when
   the player goes into or makes a room, or finishes the login.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 0x007067F0 (the same shape as MH2's LobbyReq_Level1SetGroupInfo, with another request)
s32 PersonalData_RequestSendF2(u8 *data, s32 len, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendSet_MiniDataRegist(data, len);
        return i;
    }
    return -1;
}

/* File 2's request that sends a mail to another player through the lobby server (command 0x6704). In: user_id, who it
   is for; text, the mail; onReply, the function to call when the server answers. Gives back the number of the waiting
   request, or -1 when all 128 are in use and nothing was sent. Runs when the player sends a mail from the mail screen
   (send_mail_to_targets).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 0x007067F0 (the same shape as MH2's LobbyReq_Level1SetGroupInfo, with another request)
s32 Mail_RequestSendF2(u8 *user_id, u8 *text, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_SendMail(user_id, text);
        return i;
    }
    return -1;
}

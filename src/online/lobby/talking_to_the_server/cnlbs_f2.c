/* FILE 2 ONLY | online > lobby > talking to the server > cnlbs_f2.c */
/* NETWK.BIN: File 2's own answers, requests and getters that File 1 does not have.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c.
   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "capcom/lbnet.h"
#include "lobby_talking_to_the_server_decls.h"
#include "capcom/lobby_cmd.h"
#pragma readonly_strings on

/* Takes the lobby server's answer to "where is this player?". If the search worked, it reads where the player is (which
   plaza, lobby and room, and what kind of place). Then it calls the function that was waiting for the answer.
   Runs when that answer from the server arrives (the connection code finds it by the message's number in
   gLobbyCmdHandler).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x005A2D10 (same shape as MH1's _cnet_RecvFromLbs_AnswerSearchUser, with File 2's own reader)
void UserSearch_TakeAnswerF2(void) {
    if (CnetSys_w.rres == 0) {
        UserSearch_ReadPlace();
    }
    _cnet_Return_CallBack(0);
}

#pragma readonly_strings on

/* Asks the lobby server to find a player by their id (server request 0x6707). In: user_id, the id's text: 6 letters
   are sent (the code's size switch MH2V picks 6 for this game; built for Monster Hunter 2 the same code sends 12).
   Out: the request's running number, which pairs the answer with it. Runs when the player searches for a user by id on
   the user search screen (UserSearch_Send).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x005A2D50
int UserSearch_RequestByIdF2(int user_id) {
    int cmd = SetSendCommand(&send_work, LOBBY_CMD_USER_SEARCH_BY_ID) & 0xFFFF;
    SetSendStringData2(&send_work, user_id, MH2V(6, 0xC));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

#pragma readonly_strings on

/* Sends lobby server message 0x61A1, which carries nothing but its number. File 2 sends it once, while signing in to
   the lobby: right after the fourth echo of the connection test and the "first data" message (Cnet_TakeEcho). What the
   server does with it is not known yet; the name says when it is sent. The game calls it from Cnet_TakeEcho.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x005AB680
void Cnet_SendAfterEchoTest(void) {
    SetSendCommand(&send_work, LOBBY_CMD_61A1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Gives the number of plazas (the lobby server's top level) the server reported. In: count, where to put it. Out:
   always 0. Runs when the server answers the plaza list's request (PlazaList_TakeAnswer).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Cnet_GetPlazaCountF2(u16 *count) {
    /* The count kept in the lobby connection's notes (CnetSys_w); the code names its place as in File 1 and a
       helper (CNET_F1) moves it to File 2's place. */
    *count = CNET_F1(u16, 0x488C);
    return 0;
}

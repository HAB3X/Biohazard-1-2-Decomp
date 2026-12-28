/* FILE 2 ONLY | online > lobby > talking to the server > lobby_callbacks_f2.c */
/* NETWK.BIN, File 2: lobby request callbacks of its room screen (screen 0xE).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "netwk_f2_screens.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_callbacks_f2_decls.h"

void cnLBS_Get_RoomMemberList(u16, char *, char *, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);

/* Hears the lobby server's answer to "may I enter this lobby?", on the lobby list (Room_StepEnterPickedLobby asks). If
   the screen was waiting for that answer (the screens' waiting mark is 5, the lobby entry): on yes (0) the screen goes
   on to its next step; on no it closes the "please wait" box (message box 0x4C) and goes back to lobby screen 11, the
   screen that enters the lobby's levels. Nothing happens on lobby screen 6, the connection-lost screens: an answer that
   comes after them is too late. In: res, the server's answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyEnter_TakeAnswerF2(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep[0]++;
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        }
    }
}

/* Hears the server's answer to "who is in this room?" on the room screen (front end screen 0xE; Room_StepReadMembers
   asks). It moves the screen on a step, empties the four member places of the room screen's notes (gRoomMembers, 0xEA0
   bytes: 3,744) and, if the answer was good, fills each place with a member's id, name and short profile (the room
   screen shows them). The test that the screen is not 6 is always true once it is 0xE; the original makes both.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMembers_TakeList(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6 && gNetFront[0] == 0xE) {
        gNetFrontStep3[0]++;
        memset(gRoomMembers, 0, F2_WEST(0xEA0, 0xEC0));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * F2_WEST(0x3A8, 0x3B0);

                cnLBS_Get_RoomMemberList(i, (char *)r + F2_WEST(0x2E6C, 0x309C), (char *)r + F2_WEST(0x2E74, 0x30AC), r
                                         + F2_WEST(0x2E88, 0x30C0));
            }
        }
    }
}

/* Hears the server's answer to "how many players are in this room?" on the room screen (front end screen 0xE;
   Room_StepReadMembers asks). It moves the screen's step on by one and keeps the count in that room's entry of the room
   table (PlazaInfo, one entry for each room, counted from 1; the room screen's room number is kept in gLobbyFloor); a
   failed answer counts as 0. The test that the screen is not 6 is always true once it is 0xE; the original makes both.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomPlayers_TakeCount(NetResult res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 0xE) {
        s32 n;

        gNetFrontStep3[0]++;
        n = gLobbyFloor[0];
        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].joined);
        } else {
            PlazaInfo[n - 1].joined = 0;
        }
    }
}

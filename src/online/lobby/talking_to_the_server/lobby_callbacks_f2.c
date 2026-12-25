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

/* LobbyEnter_TakeAnswerF2: called when the lobby server answers "may I enter this lobby?". If the screen was waiting
   for that answer (request 5): on yes (0) the screen goes on to its next step; on no it closes the "please wait" box
   (number 0x4C) and goes back to lobby screen 11. Nothing happens on lobby screen 6, the connection-lost screens: an
   answer that comes after them is too late. In: res, the server's answer.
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

/* RoomMembers_TakeList: called when the server answers "who is in this room?" on the room screen (0xE). It moves the
   screen on a step, empties the four member places and, if the answer was good, fills each with a member's id, name
   and details. The four places sit in the lobby screens' notes (gNetFront), 936 bytes (0x3A8) apart, with the id at
   byte 0x2E6C of the first, the name at 0x2E74 and the details at 0x2E88. The test that the screen is not 6 is
   always true once it is 14 (0xE); the original makes both.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMembers_TakeList(NetResult res) {
    s32 i;

    if (gNetFront[0] != 6 && gNetFront[0] == 0xE) {
        gNetFrontStep3[0]++;
        memset(gRoomMembers, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * 0x3A8;

                cnLBS_Get_RoomMemberList(i, (char *)r + 0x2E6C, (char *)r + 0x2E74, r + 0x2E88);
            }
        }
    }
}

/* RoomPlayers_TakeCount: called when the server answers "how many players are in this room?" on the room screen
   (lobby screen 14, 0xE). It moves the screen on a step and keeps the count in that room's row of the room table
   (PlazaInfo, one row for each room, counted from 1; the room's number is kept in gLobbyFloor); a failed answer
   counts as 0. The test that the screen is not 6 is always true once it is 14; the original makes both.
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

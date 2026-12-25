/* FILE 2 ONLY | online > lobby > rooms and floors > room_list_records_f2.c */
/* NETWK.BIN, File 2: keeping the plaza, lobby and room lists up to date from the server's news (names, status, player
   counts, password details), and the caption line of the floor menu. Most functions here are handlers: the lobby hands
   each one to the lobby client for one kind of news (cnLBS_Set_CallBackNoticeEvent, online_front_end_small.c), and it
   runs when that news arrives. Each list row takes 0x15C (348) bytes; the room the news is about is the number the
   server sent last (cnetGet_Room_LastRecvNumber), counted from 1.

   Front end screens named here (gNetFront[0]): 2 the plaza screen, 4 a room, 6 the connection has ended, 14 (0xE) the
   lobby list.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "online_lobby_menus_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "room_list_records_f2_decls.h"

/* Bytes per room in the lobby tables (PlazaInfo and the tables of its size), and per room in CnetSys_w. */
#define PLAZA_RECORD_SIZE 0x15C
void RoomScreen_DrawCaption(NetWidget *w);

/* Reads plaza room's two player counts into score[0] and score[1], each capped at 9,999. Runs when the plaza list or
   the floor menu draws its player counts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_ReadPlayerCounts(u8 room, u16 *score) {
    Cnet_GetPlazaPlayerCounts(room, 2, score);
    if (score[0] > 9999) {
        score[0] = 9999;
    }
    if (score[1] > 9999) {
        score[1] = 9999;
    }
}

/* Handles news kind 1 (a member joined, or room data arrived): on a room (screen 4) or the lobby list (screen 14) it
   blocks the server's message (gServerMessageBlocked), and no message is fetched while it is set.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomScreen_NoteUpdate(void) {
    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        gServerMessageBlocked[0] = 1;
    }
}

/* Handles news kind 0xF: copies the players-in count of the plaza it names into that plaza's row (gPlazaInfo).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadPlazaJoinedUsers(room, gPlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kinds 0x14 and 0x15: copies the players-in count of the lobby it names into that lobby's row
   (gLobbyRecords).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadLobbyJoinedUsers(room, gLobbyRecords + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kind 0x18: copies the name of the room it names into that room's row (PlazaInfo, from byte 0x18).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadName(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomName(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0x18);
}

/* Handles news kind 0x1A: copies the status byte of the room it names into that room's row, byte 0xE.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadStatus(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomStatus(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xE);
}

/* Handles news kind 0x19: copies the players-in count of the room it names into that room's row.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomJoinedUsers(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kind 0x1E: copies the password details of the room it names into that room's row, byte 0xF.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadPasswordInfo(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomPasswordInfo(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xF);
}

/* Handles news kind 9 on the plaza screen (screen 2): the first time it comes (f2_D_0062E24B still 0), it reads the
   server's message into gNetFrontServerMessage for the screen to show.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaScreen_TakeNotice(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 2 && f2_D_0062E24B[0] == 0) {
        f2_D_0062E24B[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* On a room (screen 4) or the lobby list (screen 14), copies the two counts of players entered for the match in the
   room the server named last into D_0062E682 and D_0062E684. Nothing is sent to the server. Runs from the lobby's step
   function (LobbyLogin_RunStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomScreen_ReadJoinCount(void) {
    u16 room;

    if ((gNetFront[0] == 4) || (gNetFront[0] == 0xE)) {
        cnetGet_Room_LastRecvNumber(&room);
        cnLBS_Get_MatchEntryJoinUser(room, D_0062E682, D_0062E684);
    }
}

/* Starts a widget (a small task that draws one part of the screen each frame) that draws the caption line, the line of
   help under a menu, for the row the cursor is on. unk3 is the caption table to use, unk38 the one the lobby list uses,
   and unk10 points at the menu's cursor byte. Runs when the floor menu is built (PlazaMenu_Build).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Panel_StartRow(s8 unk3, s8 unk38, s32 unk10) {
    NetWidget *widget;

    widget = allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->drawn = 0;
        widget->task = RoomScreen_DrawCaption;
        widget->index = unk3;
        widget->unk38 = unk38;
        widget->unk10 = (void *)unk10;
    }
}

/* Runs every frame for the widget Panel_StartRow made: draws the caption line for the row under the cursor (row 0 when
   there is no cursor). On the lobby list's step 3, part 1, it draws the line for the lobby list's own choice
   (f2_D_0062E234) from the other table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomScreen_DrawCaption(NetWidget *w) {
    u8 *row = w->unk10;
    u8 table, idx;

    if (gNetFront[0] == 0xE && gNetFrontStep[0] == 3 && gNetFrontStep2[0] == 1) {
        draw_caption_text(w->unk38, 5, f2_D_0062E234[0]);
    } else {
        table = w->index;
        if (row == 0) {
            idx = 0;
        } else {
            idx = *row;
        }
        draw_caption_text(table, 5, idx);
    }
}

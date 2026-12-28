/* FILE 2 ONLY | online > lobby > rooms and floors > room_list_records_f2.c */
/* NETWK.BIN, File 2: keeping the plaza, lobby and room lists up to date from the server's news (names, status, player
   counts, password details), and the caption line of the floor menu. Most functions here are handlers: the lobby hands
   each one to the lobby client for one kind of news (cnLBS_Set_CallBackNoticeEvent, online_front_end_small.c), and it
   runs when that news arrives. Each list row takes 0x15C (348) bytes; the room the news is about is the number the
   server sent last (cnetGet_Room_LastRecvNumber), counted from 1.

   Front end screens named here (gNetFront[0]): 2 the plaza menu (one plaza's lobbies), 4 a room, 6 the connection
   has ended, 14 (0xE) the automatic room choice. The plaza, lobby and room records here are the game's own copies of
   the server's lists (gPlazaInfo, gLobbyRecords and, for the rooms, PlazaInfo, a name that fits poorly).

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

/* Reads the two player counts the server keeps for plaza number room (counted from 1; what each count is is not known
   yet) into score[0] and score[1], each capped at 9,999. Runs when the plaza list or the plaza menu draws its player
   counts.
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

/* Handles news kind 1 (a member joined, or room data arrived): in a room (screen 4) or the automatic room choice
   (screen 14) it sets the "hold the server's message" mark, and no message is fetched while it is set. The code does
   not say why the message is held on these two screens. Runs when that news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomScreen_NoteUpdate(void) {
    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        gServerMessageBlocked[0] = 1;
    }
}

/* Handles news kind 0xF: copies the players-in count of the plaza it names into that plaza's record. Runs when that
   news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadPlazaJoinedUsers(room, gPlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kinds 0x14 and 0x15: copies the players-in count of the lobby it names into that lobby's record. Runs
   when that news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void LobbyRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadLobbyJoinedUsers(room, gLobbyRecords + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kind 0x18: copies the name of the room it names into that room's record (its name starts 24 bytes
   in). Runs when that news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadName(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomName(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0x18);
}

/* Handles news kind 0x1A: copies the status of the room it names (a number for waiting, playing and so on) into that
   room's record. Runs when that news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadStatus(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomStatus(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xE);
}

/* Handles news kind 0x19: copies the players-in count of the room it names into that room's record. Runs when that
   news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadPlayerCount(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    Lobby_ReadRoomJoinedUsers(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Handles news kind 0x1E: copies the password mark of the room it names (whether the room needs a password) into
   that room's record. Runs when that news arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomRecord_ReadPasswordInfo(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomPasswordInfo(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xF);
}

/* Handles news kind 9 on the plaza menu (screen 2): the first time it comes (a "notice taken" mark in the front end's
   work is still 0; this sets it), it copies the server's message for the screen to show. Runs when that news
   arrives.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaScreen_TakeNotice(CNET_RES_IN(res)) {
    if (gNetFront[0] != 6 && gNetFront[0] == 2 && f2_D_0062E24B[0] == 0) {
        f2_D_0062E24B[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* In a room (screen 4) or the automatic room choice (screen 14), copies the two counts of players entered for the
   match in the room the server named last into two numbers of the front end's work (the room's start choice reads
   the first, Room_StepStartChoice). Nothing is sent to the server. Runs when that news arrives (LobbyLogin_RunStep
   hands it to the lobby client).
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

/* Puts up the plaza menu's help line: a small job (a widget) that each frame draws the line of help for the row the
   cursor is on. In: table, the caption table its lines come from; choiceTable, the table used instead while the
   automatic room choice asks its start question; cursorRow, where the menu keeps its cursor's row. Runs when the plaza
   menu is built (PlazaMenu_Build).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Panel_StartRow(s8 table, s8 choiceTable, s8 *cursorRow) {
    NetWidget *widget;

    widget = (NetWidget *)allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->drawn = 0;
        widget->task = RoomScreen_DrawCaption;
        widget->index = table;
        widget->unk38 = choiceTable;
        widget->unk10 = cursorRow;
    }
}

/* Runs every frame for the widget Panel_StartRow made: draws the caption line for the row under the cursor (row 0 when
   there is no cursor), at caption place 5. While the automatic room choice (screen 14) is at its start choice in the
   room (step 3, part 1), it draws instead the line for the choice the cursor is on there (kept in the front end's
   work), from the other table.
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

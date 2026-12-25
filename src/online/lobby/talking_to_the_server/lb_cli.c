/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lb_cli.c */
/* NETWK.BIN: what the lobby client knows of the plaza, lobby and room the player chose, two handlers for the server's
   news about rooms, and who is shown the top information. Each function stands alone; read them in any order.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_cli.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "online_lobby_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lb_cli_decls.h"


/* Answers the number of the place the player chose at one level of the lobby: level 0 the plaza, 1 the lobby, 2 the
   room (bytes 0, 4 and 8 of ClassInfo_by39). Runs when a room is opened or a match starts (ChosenRoom_Open,
   AutoRoom_StartMatch).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005C09B0
s32 cnLbc_CheckInFloorOrder(s32 level) {
    s32 r;

    switch (level & 0xFF) {
    case 0:
        r = ClassInfo_by39[0];
        break;
    case 1:
        r = ClassInfo_by39[4];
        break;
    case 2:
        r = ClassInfo_by39[8];
        break;
    }
    return r;
}


/* Answers one of the three values the offline game takes back when the online play starts its game
   (start_game_from_lobby keeps them at D_002F88B8, D_002F88C0 and D_002F88BC). The front end's byte 9 (D_0062E239)
   chooses how: when set, value 0 is the entry the ID at 0xC (D_0062E23C) finds in the ID table gNpcIdRecords (the table
   File 2's character choice lists; 0 when it is not there), value 1 is the ID itself and value 2 is 0; when clear,
   value 0 is the ID, value 1 is 0 and value 2 is byte 8 (D_0062E238). What the three values are to the offline game is
   not known yet, so the name is a placeholder.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 get_selected_room_field(s32 field) {
    s32 value;

    switch (field) {
    case 0:
        if (D_0062E239[0] != 0) {
            value = lookup_id_to_byte(D_0062E23C[0]);
            if (value == 999) {
                return 0;
            }
            return value;
        }
        return D_0062E23C[0];
    case 1:
        if (D_0062E239[0] != 0) {
            return D_0062E23C[0];
        }
        return 0;
    case 2:
        if (D_0062E239[0] != 0) {
            return 0;
        }
        return D_0062E238[0];
    }
    return 0;
}

/* Handles the server's news kind 0x29: reads the properties of the room it names (the room the server named last) into
   that room's PlazaInfo entry. The lobby hands it to the client while it logs in (LobbyLogin_RunStep).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005C1570
void CallBack_Event_RoomProperty(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomProperty(room, &PlazaInfo[room - 1].prop);
}

/* Handles the server's news kind 0x1D: reads the five player counts of the room it names into that room's PlazaInfo
   entry (info->ri[0] to ri[4]). The lobby hands it to the client while it logs in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005C1600
void CallBack_Event_RoomCapacity(void) {
    u16 room;
    NetPlazaInfo *info;

    cnetGet_Room_LastRecvNumber(&room);
    info = &PlazaInfo[room - 1];
    cnLBS_Get_RoomJoinInfo(room, &info->ri[0], &info->ri[1], &info->ri[2], &info->ri[3], &info->ri[4]);
}

/* Answers 1 when the server's top information (the news the lobby shows at its start) is shown to this player, else 0.
   level comes with the news; it lets through players by how they entered the lobby (gLobbyEntryKind): 1 only kind 1, 2
   kinds 1 and 3, 3 all three kinds, 0 none. Runs when the lobby is about to show the top information
   (TopInfo_StepNotice).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 check_top_information_level(s32 level) {
    switch (level & 0xFF) {
    case 0:
        return 0;
    case 1:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        break;
    case 2:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        break;
    case 3:
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        break;
    }
    return 0;
}

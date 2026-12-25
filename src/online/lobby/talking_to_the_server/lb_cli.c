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


/* Gives back the number of the place the player chose at one level of the lobby: level 0 the plaza, 1 the lobby, 2 the
   room (bytes 0, 4 and 8 of the chosen-place notes, ClassInfo_by39). Runs when a room is opened or a game starts or
   ends (ChosenRoom_Open, AutoRoom_StartMatch, MatchStart_Run and others).
   Name: from Monster Hunter 1's symbols.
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


/* Gives back one of three values the offline game takes when an online game starts (start_game_from_lobby keeps them
   for it; File 2's Session_PickVariant reads value 0). A setting byte of the lobby's notes picks how. When it is set,
   value 0 is the entry the lobby's chosen id finds in the character id table (gNpcIdRecords; that table ends at id 999,
   "not found", which gives 0), value 1 is the id itself and value 2 is 0. When it is clear, value 0 is the id, value 1
   is 0 and value 2 is another byte of the lobby's notes. What the three values are to the offline game is not known
   yet, so the name is a placeholder.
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

/* Hears event 0x29, news that a room's properties changed (the room's settings word; what each part holds is not known
   yet): reads them for the room the server named last into that room's entry of the room table (PlazaInfo, rooms
   counted from 1, so room 1 is entry 0). The login (LobbyLogin_RunStep) sets it to hear that event.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005C1570
void CallBack_Event_RoomProperty(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_RoomProperty(room, &PlazaInfo[room - 1].prop);
}

/* Hears event 0x1D, news of how full a room is: reads the room's five player counts (what each counts is not known yet)
   for the room the server named last into that room's entry of the room table (rooms counted from 1). The login
   (LobbyLogin_RunStep) sets it to hear that event.
   Name: from Monster Hunter 1's symbols.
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

/* Gives back 1 when the server's top information (the news the lobby shows at its start) is for this player, else 0.
   level comes with the news and picks players by how they came into the lobby (gLobbyEntryKind: set to 1 at the account
   choice, 2 at the start of the avatar scene, 3 when a game starts from a room): level 1 lets kind 1 through, 2 kinds 1
   and 3, 3 all three kinds, 0 none. Runs when the lobby is about to show the top information (TopInfo_StepNotice).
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

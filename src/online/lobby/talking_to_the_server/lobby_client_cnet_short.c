/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lobby_client_cnet_short.c */
/* NETWK.BIN: small pieces of the lobby client (the part of the game that talks to Capcom's lobby server, the computer
   that runs the online plazas, lobbies and rooms). They handle the server's short answers when the player enters a
   plaza, lobby or room or makes a room, keep File 1's name and password permissions for rooms, and run the job that
   reads the player's personal records (their best scores per scenario) at the end of the login. Start at
   cnLBS_Read_PersonalRecord; its job (__cnet_bgProg_ReadPersonalRecord) and its request (__cnet_SendReq_PersonalRecord)
   follow. The others stand alone.

   How the games differ: the battle result request and the two permission answers are in File 1 only. File 1 asks for up
   to 48 records and two parts of each; File 2 for up to 11 and one part.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_client_cnet_short_decls.h"
#include "capcom/lobby_cmd.h"

void __cnet_bgProg_ReadPersonalRecord(int);
/* The server's message 0x6138 asks for the record of the game just played: the game sends it (Lbs_AnswerMatchRecord),
   but only while the login job (burst job 0) runs. Runs when the message comes in, from the lobby client's message
   table (gLobbyCmdHandler).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestBattleResult(void) {
    if (CnetSys_w.burst[0].state != 0) {
        Lbs_AnswerMatchRecord();
    }
}

/* Starts burst job 8 (one of the lobby client's background jobs of several messages, run one step each frame: 30 a
   second), which asks the server for the player's personal records (their past results; lobby_record.c copies them for
   the records screens). n is how many records, numbers the record numbers (File 1 at most 48, File 2 at most 11), cb
   the function told when all the answers are in. The count is also written as the first byte of the place the answers
   go. Gives back 0 when the job started, -1 when it is already running. Runs on the last login screen
   (LoginFinish_RunStep).
   Name: worked out from what it does.
   Code note: D_006876D9 is filled through CnetSys_w at its offset; written by its own name, the code is two
   instructions shorter than the original.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Read_PersonalRecord(u8 n, u8 *numbers, void (*cb)()) {
    s32 i;

    if (CnetSys_w.burst[8].state == 0) {
        /* Clear the list of numbers and the place the answers go (26,892 bytes in File 1, 3,084 in File 2); the
           answers' place starts with the count of records, set below. */
        memset(D_006876D9, 0, BY_GAME(0x30, 0xB));
        memset(D_0067E7C4, 0, BY_GAME(0x690C, 0xC0C));
        /* Keep the count to the most the list holds, then copy the numbers in. */
        if (n > BY_GAME(0x30, 0xB)) {
            n = BY_GAME(0x30, 0xB);
        }
        D_006876D8[0] = n;
        D_0067E7C4[0] = n;
        for (i = 0; i < n; i++) {
            ((u8 *)&CnetSys_w + i)[BY_GAME(0x3C029, 0x36755)] = numbers[i];
        }
        /* Start the job at its first step. */
        CnetSys_w.burst[8].cb = cb;
        CnetSys_w.burst[8].state = 1;
        CnetSys_w.burst[8].run = __cnet_bgProg_ReadPersonalRecord;
        CnetSys_w.burst[8].x21 = 0;
        return 0;
    }
    return -1;
}

/* __cnet_SendReq_PersonalRecord: __cnet_SendReq_ stands for request to the lobby server.
   Asks the server for one part (part: 0 or 1) of one of the player's personal records (entry; command 0x6145). File 1's
   records come in two parts (part 1 also lists the players of that result), File 2's in one. The record job
   (__cnet_bgProg_ReadPersonalRecord) sends one or two each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_SendReq_PersonalRecord(s32 part, s32 entry) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PERSONAL_RECORD, 0x29));
    SetSendData8(&send_work, part);
    SetSendData8(&send_work, entry);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Clears the lobby client: marks it not connected, clears a few of its other numbers (their use is not known yet), and
   empties every waiting request and burst job. Always gives back 0. Runs when the online screens start or start again
   (FrontEnd_Reset, FrontEnd_Setup, FrontEnd_Restart).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 reset_net_session_state(void) {
    CnetSys_w.active = 0;
    CnetSys_w.x14 = 0;
    CNET_F1(s32, 0x4) = 0;
    CNET_F1(s32, 0x8) = 0;
    CNET_F1(s16, 0x10) = 0;
    CNET_F1(s16, 0x12) = 0;
    CNET_F1(s32, 0xC) = 0;
    CNET_F1(s8, 0x1469) = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
    return 0;
}

/* _cnet_RecvFromLbs_AnswerPlazaEntry: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to entering a plaza (command 0x6207): when it worked (result 0), the plaza becomes the one the
   player is in. Either way the code that asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives,
   after the player picks a plaza.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerPlazaEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerPlazaExit: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to leaving the plaza (command 0x6306): when it worked, the player is in no plaza now. Either way
   the code that asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives, after the player backs
   out of a plaza.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerPlazaExit(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_ClearEntryFloorInfo(0);
    }
    _cnet_Return_CallBack(0);
}

/* The server's answer to entering a lobby (command 0x6305): when it worked, the lobby becomes the one the player is in.
   Either way the code that asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives, after the
   player picks a lobby.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerLobbyEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomCreate: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to making a room (command 0x6407): when it worked, the new room becomes the one the player is in.
   Either way the code that asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives, after the
   player makes a room.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerRoomCreate(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* Makes a room: keeps the room's settings (name, password and rules) and starts burst job 6
   (__cnet_bgProg_RoomSetRule), which sends them to the server, telling cb when it is done. Answers 0 when the job
   started, -1 when it is already running (the settings are copied either way). Runs when the player makes a room
   (Room_Make, and QuickEntry_MakeRoom for a quick game).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 create_slot_sm_arm(NetRoomMake *settings, void (*cb)()) {
    CnetSys_w.rule = *settings;
    if (CnetSys_w.burst[6].state == 0) {
        CnetSys_w.burst[6].cb = cb;
        CnetSys_w.burst[6].state = 1;
        CnetSys_w.burst[6].run = __cnet_bgProg_RoomSetRule;
        CnetSys_w.burst[6].x21 = 0;
        return 0;
    }
    return -1;
}

/* _cnet_RecvFromLbs_AnswerRoomEntry: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to entering a room (command 0x6406): when it worked, the room becomes the one the player is in.
   Either way the code that asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives, after the
   player picks a room.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerRoomEntry(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomNamePermission: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to "may a room's name be changed?" (command 0x6601): when it worked, keeps its one byte (the
   answer) in the room rule table (the server's list of a room's rules and what may be set). Either way the code that
   asked hears the result (_cnet_Return_CallBack). Runs when that answer arrives, while the room settings screen fills
   in.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomNamePermission(void) {
    u8 permission;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&permission);
        CnetSys_w.ruletbl.name_perm = permission;
    }
    _cnet_Return_CallBack(0);
}

/* _cnet_RecvFromLbs_AnswerRoomPasswordPermission: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to "may a room's password be set?" (command 0x6602): when it worked, keeps its one byte (1: yes;
   making a room sends the password only then) in the room rule table. Either way the code that asked hears the result
   (_cnet_Return_CallBack). Runs when that answer arrives, while the room settings screen fills in.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomPasswordPermission(void) {
    u8 permission;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&permission);
        CnetSys_w.ruletbl.pw_perm = permission;
    }
    _cnet_Return_CallBack(0);
}

/* Burst job 8, one step each frame (30 a second): asks for each of the player's personal records in turn, waits for
   every answer, then tells the code that started it. The job counts the records asked for and the answers (each
   answer's reader adds 1).
   Step map: 0 clear the counts; 1 ask for one record a frame until all are asked; 2 wait until all answers are in; 3
   stop the job and tell the caller (result 0). Runs after cnLBS_Read_PersonalRecord starts it, on the last login
   screen.
   Name: worked out from what it does.
   How the games differ: File 1 asks for parts 0 and 1 of each record (part 1 also lists the players of that result) by
   its number, so it waits for twice the count of answers; File 2 asks for part 0 only, by the record's place in the
   list.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_bgProg_ReadPersonalRecord(int slot) {
    CNET_RES res;
    s32 i;
    u8 *number;
    u8 k;
    CNET_BURST *job = &CnetSys_w.burst[8];

    if (job->state != 0) {
        switch (job->x21) {
        case 0:
            /* Step 0: no records asked for yet, no answers yet. */
            job->x21++;
            job->res = 0;
            job->a0C = 0;
            break;
        case 1:
            /* Step 1: ask for the next record; after the last, go on to step 2. */
#ifdef VERSION_F2
            k = job->a0C;
            __cnet_SendReq_PersonalRecord(0, k);
            job->a0C++;
            k++;
            if (k >= D_006876D8[0]) {
                job->x21++;
            }
#else
            i = job->a0C;
            number = &D_006876D9[i];
            __cnet_SendReq_PersonalRecord(0, *number);
            __cnet_SendReq_PersonalRecord(1, *number);
            job->a0C++;
            if (i + 1 >= D_006876D8[0]) {
                job->x21++;
            }
#endif
            break;
        case 2:
            /* Step 2: wait until every answer has come. */
            if (job->res >= BY_GAME(D_006876D8[0] * 2, D_006876D8[0])) {
                job->x21++;
            }
            break;
        case 3:
            /* Step 3: stop the job and tell the caller it worked. */
            job->state = 0;
            job->x21 = 0;
            res.val = 0;
            job->cb(res, &res);
            break;
        }
    }
}

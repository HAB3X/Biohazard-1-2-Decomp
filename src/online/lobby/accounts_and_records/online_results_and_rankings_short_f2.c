/* FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/online/lobby/accounts_and_records/online_results_and_rankings_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
/* NETWK.BIN: short functions of the online results and rankings. */
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "lobby_accounts_and_records_f2_decls.h"
#include "results_and_rankings_short_f2_decls.h"

/* All six functions below are "answer handlers": the lobby code gives one to a request it sends to the server, and
   the lobby connection calls it when the server's answer arrives. Each moves the waiting screen on a step. None does
   anything on lobby screen 6, the connection-lost screens (connection_lost_steps.c): an answer that arrives after
   the player has been sent there is too late to matter. gNetFrontAwaitedRequest holds the number of the request the
   screen is waiting for; 0 is none. */

/* advance_download_sub_step: the server has answered a file download request that Download_StepFiles sent while
   File 2 fetches the lobby's files: moves the download on to its next part (gNetDownloadSubStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void advance_download_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetDownloadSubStep[0] += 1;
    }
}

/* RoomMake_OnRoomMadeAnswer: the server has answered "make my room" (request 0xC) for the player's new room
   (Room_Make, room_join_and_create_steps.c). If the screen was waiting for that answer, it stops waiting and goes on
   a step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMake_OnRoomMadeAnswer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* RoomMake_OnRoomSettingsAnswer: the server has answered "set my room's settings" (request 0xE: the disc and the
   game mode) for the player's new room (Room_Make). If the screen was waiting for that answer, it stops waiting and
   goes on a step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomMake_OnRoomSettingsAnswer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* advance_lobby_sub_step: the server has answered the match data that Room_SendMatchData sends before a match: moves
   the lobby screen's smaller step counter on (gNetFrontSubStep, the step inside the screen's current step).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void advance_lobby_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

/* QuickEntry_OnRoomMadeAnswer: RoomMake_OnRoomMadeAnswer's twin (request 0xC, "make my room") for the room that
   quick entry makes (QuickEntry_MakeRoom, end_of_netwk_short.c). The code is the same; only the screen that hands it
   over differs.
   Runs once, when the server answers QuickEntry_MakeRoom's request.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void QuickEntry_OnRoomMadeAnswer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* QuickEntry_OnRoomSettingsAnswer: RoomMake_OnRoomSettingsAnswer's twin (request 0xE, "set my room's settings")
   for the room that quick entry makes (QuickEntry_MakeRoom). The code is the same; only the screen that hands it
   over differs.
   Runs once, when the server answers QuickEntry_MakeRoom's request.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void QuickEntry_OnRoomSettingsAnswer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

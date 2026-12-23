/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > automatic_room_choice.c */
/* NETWK.BIN: the automatic room choice, which looks through the plazas, lobbies and rooms for a room to join.
 * Start at service_auto_room_flow, which runs it each frame while nothing else holds the screen.
 *
 * Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
 * itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "online_lobby_keyboard_decls.h"
#include "engine_drawing_decls.h"
#include "automatic_room_choice_decls.h"

void dispatch_auto_room_search();
void AutoRoom_RunFrame();
void dispatch_auto_room_flow(u8 *);

/* Each frame while nothing else holds the screen: runs the automatic room choice.
   File 1 JP/US + File 2 only. */
void service_auto_room_flow(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (((s8 *)w)[1]) {
        case 0:
            dispatch_auto_room_flow(w);
            break;
        }
    }
}

#ifdef VERSION_F2
void Room_StepEnterPickedLobby(u8 *);
void Room_RunWaiting(u8 *, s32);
/* Runs the stage of the automatic room choice that its work says.
   File 2 only. */
void dispatch_auto_room_flow(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        LobbyList_StepChoose(o);
        break;
    case 1:
        softkbd_try_open();
        run_chat_line();
        Room_StepEnterPickedLobby(o);
        break;
    case 2:
        softkbd_try_open();
        run_chat_line();
        RoomEntry_Run(o);
        break;
    case 3: {
        s32 r;

        softkbd_try_open();
        r = run_chat_line();
        if (r == 0) {
            o[0x98A] = 1;
        }
        Room_RunWaiting(o, r);
        break;
    }
    case 4:
        func_005D2B80();
        break;
    }
}
#else
/* Runs the stage of the automatic room choice that its work says.
   File 1 JP/US only. */
void dispatch_auto_room_flow(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        LobbyList_Step(o);
        break;
    case 1:
        dispatch_auto_room_search(o);
        break;
    case 2:
        AutoRoom_RunFrame(o);
        break;
    }
}
#endif

void PlazaList_Request(u8 *);

/* Shows the status and runs the step of the room search: list thirty rooms, pick one, then join it.
   File 1 JP/US only. */
void dispatch_auto_room_search(u8 *w) {
    Loading_DrawPicture();
    w[0x44A] = 1;
    switch (*(s8 *)(w + 0xF)) {
    case 0:
        PlazaList_Request(w);
        break;
    case 1:
        QuickEntry_PickRoom(w);
        break;
    case 2:
        QuickEntry_Enter(w);
        break;
    case 3:
        QuickEntry_MakeRoom(w);
        break;
    case 4:
        show_notice_then_return_to_menu(w);
        break;
    }
}

void AutoRoom_StartMatch();

/* Each frame while nothing else holds the screen: runs the step after the room was joined, then updates the lobby's
   players.
   File 1 JP/US only. */
void AutoRoom_RunFrame(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 0xF)) {
        case 0:
            MatchStart_Run(w);
            break;
        case 1:
            AutoRoom_StartMatch(w);
            break;
        case 2:
            do_nothing_a(w);
            break;
        case 3:
            leave_joined_room_after_fade(w);
            break;
        }
        update_lobby_avatars();
    }
}

/* Starts the match from the joined room, then waits before starting over.
   File 1 JP/US only. */
void AutoRoom_StartMatch(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
    case 1:
        w[0x962] = 1;
        cnLbc_CheckInFloorOrder(2);
        break;
    case 2:
        cnLBS_MatchStart();
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0;
        break;
    case 3:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10] = 0;
        }
        break;
    }
}

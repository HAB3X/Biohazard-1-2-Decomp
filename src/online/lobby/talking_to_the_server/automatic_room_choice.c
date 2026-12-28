/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > automatic_room_choice.c */
/* NETWK.BIN (the online program): the automatic room choice, which looks through a lobby's rooms for one to join, so
   the player gets into a game without picking one. Start at service_auto_room_flow, which runs it each frame while
   nothing else holds the screen. The front end's work keeps the screen's progress in step numbers: its stage (byte
   0xE), the step inside that stage (byte 0xF) and the part inside that step (byte 0x10). Frames are at 30 a second.

   Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Runs the automatic room choice for one frame, when no request from the server needs the screen first
   (FrontEnd_HandleRequests answers 0). Runs every frame while the automatic room choice is on screen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void service_auto_room_flow(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (((s8 *)w)[1]) {
        case 0:
            dispatch_auto_room_flow(w);
            break;
        }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        ListRefresh_Take(w, 1);
#endif
    }
}

#ifdef VERSION_F2
void Room_StepEnterPickedLobby(u8 *);
void Room_RunWaiting(u8 *, s32);
/* File 2: runs the stage of the automatic room choice the work notes: 0 choose a character from the pick list
   (LobbyList_StepChoose), 1 enter the lobby, 2 find and enter a room, 3 wait in the room, 4 nothing (func_005D2B80 is
   empty). In stages 1 to 3 the chat line and the on-screen keyboard work too. Runs every frame from
   service_auto_room_flow.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Stage 3: waiting in the room; while the chat line is closed (its answer is 0) the pop-up menu may open
           (work byte 0x98A, which the menu button checks). */
        s32 r;

        softkbd_try_open();
        r = run_chat_line();
        if (r == 0) {
            o[NF2(0x98A)] = 1;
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
/* File 1: runs the stage of the automatic room choice the work notes: 0 the list of lobbies, 1 the room search
   (dispatch_auto_room_search), 2 the joined room (AutoRoom_RunFrame). Runs every frame from service_auto_room_flow.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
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

/* File 1's room search, one step a frame, with the loading picture shown: 0 ask for the list of rooms
   (PlazaList_Request, an older name: it fetches the lobby's 30 rooms), 1 pick one, 2 join it, 3 make a room when none
   suits, 4 show a notice and go back to the menu. Every frame it also sets a work byte whose use is not known yet (byte
   0x44A). Runs every frame of the automatic room choice's stage 1 (dispatch_auto_room_flow).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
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

/* File 1, after a room was joined: runs its step: 0 bring the room up (MatchStart_Run: fade, ask the server, play the
   room's music and bring the players' figures in), 1 start the match (AutoRoom_StartMatch), 2 nothing, 3 leave the
   room after a fade. Then it moves the lobby's player figures. Runs every frame of stage 2, when no server request
   needs the screen first (FrontEnd_HandleRequests answers 0).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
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

/* File 1: starts the game from the joined room. Part 0 runs on into part 1, which every frame allows the pop-up menu
   (work byte 0x962) and looks up the chosen room's number (cnLbc_CheckInFloorOrder(2)), throwing the answer away;
   nothing is sent to the server, and nothing in this function moves part 1 on, so it waits there until another part of
   the front end changes the part. Part 2 tells the server the match starts and sets a countdown of 0 frames; part 3
   waits one frame and starts over at part 0. Runs every frame of that step (AutoRoom_RunFrame).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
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

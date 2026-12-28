/* FILE 2 ONLY | online > lobby > rooms and floors > room_entry_f2.c */
/* NETWK.BIN, File 2: small parts of being in an online room: closing the user search, restarting the room entry, the
   room's waiting steps, the answer to going back to the plaza, and the room screen's member and blink widgets. A
   screen's place is kept in four step counters (work->step, step2, step3, step4), from the biggest stage to the
   smallest.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "room_entry_f2_decls.h"

/* Closes the user search and goes back to the page it was opened from: to that page's start (how 0), or to its step
   0, part 6 (how 1; the room page, RoomScreen_Run, passes 1). how 2 (no call passes it) goes to step 3 with the
   cursor at the top, restoring the kept cursor from the front end's work. Runs when the player leaves the user search
   (RoomScreen_Run, FrontEnd_RunSecondScreen, run_lobby_subscreen).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UserSearch_Close(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    if (how != 2) {
        if (how != 1) {
            work->step = 0;
            work->step2 = 0;
            work->step3 = 0;
            work->step4 = 0;
            return;
        }
        work->step = 0;
        work->step2 = 6;
        work->step3 = 0;
        work->step4 = 0;
        return;
    }
    work->step = 3;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
    work->menuCursor = 0;
    work->unk900 = work->unk44C;
    work->keptCursor = 0;
}

/* Takes the player back into the automatic room choice's room stage (step 3): when how is 0, at part 3 (Room_StepLeave,
   leaving the room); else at part 2 (going back to the plaza, Room_StepReturnToPlaza), with two work marks set whose
   use is not known yet. It also restarts the background exchange with the server, sets one of its notes to 2 (what 2
   is is not known yet) and stops the room's one-minute timer. Runs on the automatic room choice (screen 14) when a
   request from the server cut in (FrontEnd_HandleRequests).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomEntry_Restart(NetF2Work *work, s32 how) {
    if (how == 0) {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 3;
        work->step3 = 0;
        work->step4 = 0;
    } else {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 2;
        work->step3 = 0;
        work->step4 = 0;
        work->unk443 = 1;
        work->unk4AF = 1;
    }
    NetFront_ResetBackground(work);
    work->unk45D = 2;
    work->unk13F7 = 0;
}


/* Runs the part of waiting in a room that w->step2 says: 0 read the room's members from the server, 1 the start choice
   (only while the chat line is not in use: busy is the chat line's answer, 0 when it is closed), 2 go back to the
   plaza, 3 leave the room. Runs every frame while the player waits in a room the automatic room choice entered
   (dispatch_auto_room_flow).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_RunWaiting(NetF2Work *w, s32 busy) {
    switch (w->step2) {
    case 0:
        Room_StepReadMembers(w, busy);
        break;
    case 1:
        if (busy == 0) {
            Room_StepStartChoice(w);
        }
        break;
    case 2:
        Room_StepReturnToPlaza(w);
        break;
    case 3:
        Room_StepLeave(w);
        break;
    }
}

/* Does nothing (empty in the original). The automatic room choice calls it (dispatch_auto_room_flow).
   Games: File 2 only.
   Versions: Japanese. */
void func_005D2B80(void) {
}

/* Does nothing (empty in the original). The room's start choice calls it (Room_StepStartChoice).
   Games: File 2 only.
   Versions: Japanese. */
void func_005D2B90(void) {
}

/* Takes the server's answer to going back to the plaza (awaited request 0x23, sent by Room_StepReturnToPlaza, which
   asks to enter only the plaza level; hence the name): the step moves on and the result is noted for it (1 it went
   through, 2 it did not). Ignored once the connection has ended (screen 6) or when that request is not the one
   waited for. Runs when the server answers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Room_TakeEnterLevelsAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)gNetFront;

    if (gNetFront[0] != 6 && w->request == 0x23) {
        w->request = 0;
        w->step3++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Makes the automatic room choice's widgets (small tasks that draw a part of the screen each frame): the heading and
   the name of the player's pick (picture 0x121, RoomSlots_DrawMember), then two blinking marks (pictures 0xD9 and
   0xDA, RoomSlots_DrawBlinkMark). owner is the place of a switch the widgets read each frame: while it is not 0 they
   show; at 0 they end. All three get a widget setting of -31 (-0x1F) whose use is not known yet. Runs when the
   automatic room choice opens its character pick (LobbyList_StepChoose).

   Only the first widget is checked for a free slot; the two marks are not.
   Name: worked out from what it does (first given by the PAL server project's labels).

   Games: File 2 only.
   Versions: Japanese. */
void Room_UiBuildTasks(void *owner) {
    NetWidget *w;
    s32 i;

    w = (NetWidget *)allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->drawn = 1;
        w->task = RoomSlots_DrawMember;
        w->pic = 0x121;
        w->unk10 = owner;
        w->unk34 = -0x1F;
        for (i = 0; i < 2; i++) {
            w = (NetWidget *)allocate_first_free_overlay_callback();
            w->inUse = 1;
            w->drawn = 1;
            w->channel = i;
            w->index = 0;
            w->pic = i + 0xD9;
            w->task = RoomSlots_DrawBlinkMark;
            w->unk10 = owner;
            w->unk34 = -0x1F;
        }
    }
}

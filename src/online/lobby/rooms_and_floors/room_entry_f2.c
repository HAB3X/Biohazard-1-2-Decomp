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

/* Closes the user search and goes back to the page it was opened from: from that page's start (how 0) or at its step 6
   (how 1). how 2 (no call passes it) goes to step 3 with the cursor at the top. Runs when the player leaves the user
   search (RoomScreen_Run, FrontEnd_RunSecondScreen).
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
    work->unk901 = 0;
}

/* Takes the player back into the room entry at step 3: part 3 when how is 0, else part 2 with two marks set (unk443,
   unk4AF). It also redraws the background, sets unk45D to 2 and stops the room's one-minute timer (unk13F7). Runs on
   the lobby list (screen 0xE) when a request was cut short (FrontEnd_HandleRequests).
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
   (only when busy is 0), 2 go back to the plaza, 3 leave the room. Runs every frame while the player waits in a room
   (the automatic room choice's dispatch_auto_room_flow).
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

/* Takes the server's answer to the request to go back to the plaza (request 0x23, sent by Room_StepReturnToPlaza): the
   step moves on and unk98F notes 1 when it went through, 2 when it did not. Ignored once the connection has ended
   (screen 6) or when that request is not the one waiting.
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

/* Makes the room screen's widgets (small tasks that draw a part of the screen each frame) for owner: the chosen
   member's heading and name (picture 0x121, RoomSlots_DrawMember), then two blinking marks (pictures 0xD9 and 0xDA,
   RoomSlots_DrawBlinkMark). Runs when the room screen opens from the lobby list (LobbyList_StepChoose).

   Only the first widget is checked for a free slot; the two marks are not.
   Name: worked out from what it does (first given by the PAL server project's labels).

   Games: File 2 only.
   Versions: Japanese. */
void Room_UiBuildTasks(void *owner) {
    NetWidget *w;
    s32 i;

    w = allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->drawn = 1;
        w->task = RoomSlots_DrawMember;
        w->pic = 0x121;
        w->unk10 = owner;
        w->unk34 = -0x1F;
        for (i = 0; i < 2; i++) {
            w = allocate_first_free_overlay_callback();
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
